/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/24 23:02:34

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

	  https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "StringUtil.h"
#include "ServerInfo.h"
#include "HttpServer.h"
#include "controller/Router.h"
#include "controller/OtherComponent.hpp"
#include "DbInit.h"

#ifdef LINUX
#include "NacosClient.h"
#include <unistd.h>
#include <limits.h>
#else
#include <windows.h>
#include <io.h>
#endif

/**
 * 查找配置文件路径
 * 尝试多个可能的路径位置，返回找到的配置文件路径
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return 找到的配置文件路径，如果都找不到则返回默认路径
 */
std::string findConfigFile(int argc, char* argv[]) {
	std::string configFileName = "conf/data-source.yaml";
	std::vector<std::string> possiblePaths;
	
	// 路径1：相对于当前工作目录（原有逻辑）
	possiblePaths.push_back("./conf/data-source.yaml");
	
	// 路径2：相对于可执行文件所在目录
	if (argc > 0 && argv[0] != nullptr) {
		std::string exePath = argv[0];
#ifdef LINUX
		// Linux: 使用 realpath 获取可执行文件的实际路径
		char resolvedPath[PATH_MAX];
		if (realpath(exePath.c_str(), resolvedPath) != nullptr) {
			std::string fullPath = resolvedPath;
			// 手动提取目录路径（避免使用 dirname，因为它会修改输入）
			size_t lastSlash = fullPath.find_last_of('/');
			if (lastSlash != std::string::npos) {
				std::string exeDir = fullPath.substr(0, lastSlash);
				possiblePaths.push_back(exeDir + "/" + configFileName);
				// 如果可执行文件在 build 目录下，尝试上级目录
				if (exeDir.find("build") != std::string::npos) {
					size_t pos = exeDir.find_last_of('/');
					if (pos != std::string::npos) {
						std::string parentDir = exeDir.substr(0, pos);
						possiblePaths.push_back(parentDir + "/" + configFileName);
					}
				}
			}
		}
#else
		// Windows: 使用 GetModuleFileName 获取可执行文件路径
		char modulePath[MAX_PATH];
		if (GetModuleFileNameA(nullptr, modulePath, MAX_PATH) > 0) {
			std::string exePath = modulePath;
			size_t pos = exePath.find_last_of("\\/");
			if (pos != std::string::npos) {
				std::string exeDir = exePath.substr(0, pos);
				possiblePaths.push_back(exeDir + "\\" + configFileName);
			}
		}
#endif
	}
	
	// 尝试每个路径，找到第一个存在的文件
	for (const auto& path : possiblePaths) {
#ifdef LINUX
		if (access(path.c_str(), F_OK) == 0) {
#else
		if (_access(path.c_str(), 0) == 0) {
#endif
			return path;
		}
	}
	
	// 如果都找不到，返回第一个路径作为默认（用于错误提示，但会在调用处检查文件是否存在）
	// 这样可以给出明确的错误信息
	return possiblePaths.empty() ? "./conf/data-source.yaml" : possiblePaths[0];
}

/**
 * 服务器参数解析
 * 注意：
 * 参数中数据需要满足一定的格式，如：sp=8090、sn=feign-cpp-sample
 * 前缀与真实值之间使用=分隔
 */
void parseServerArgs(int argc, char* argv[]) {
	// 服务器端口
	std::string serverPort = "8090";
	// 数据库连接信息
	std::string dbUsername = "";
	std::string dbPassword = "";
	std::string dbName = "";
	std::string dbHost = "";
	int dbPort = -1;
	int dbMax = -1;
#ifdef LINUX
	// Nacos配置参数
	std::string nacosAddr = "";
	std::string nacosNs = "";
	std::string serviceName = "";
	std::string regIp = "";
#endif

	// 开始解析
	int currIndex = 1;
	int setDbParamNum = 0;
	while (currIndex < argc)
	{
		// 拆分字符串
		auto args = StringUtil::split(argv[currIndex], "=");
		// 判断参数是否合法
		if (args.size() != 2)
		{
			cout << "arg: " << argv[currIndex] << ", format error." << endl;
			exit(1);
		}

		// 根据参数前缀对不同属性赋值
		std::string prefix = args[0];
		std::string val = args[1];
		if (prefix == "sp") serverPort = val;
		else if (prefix == "du")
		{
			setDbParamNum++;
			dbUsername = val;
		}
		else if (prefix == "dp")
		{
			setDbParamNum++;
			dbPassword = val;
		}
		else if (prefix == "dn")
		{
			setDbParamNum++;
			dbName = val;
		}
		else if (prefix == "dh")
		{
			setDbParamNum++;
			dbHost = val;
		}
		else if (prefix == "dP")
		{
			setDbParamNum++;
			dbPort = atoi(val.c_str());
		}
		else if (prefix == "dm") dbMax = atoi(val.c_str());
#ifdef LINUX
		else if (prefix == "na") nacosAddr = val;
		else if (prefix == "ns") nacosNs = val;
		else if (prefix == "sn") serviceName = val;
		else if (prefix == "ip") regIp = val;
#endif
		// 更新索引
		currIndex++;
	}

	// ========== 数据库配置读取策略 ==========
	// 优先策略：使用命令行参数（如果提供了足够的参数）
	// 回退策略：如果未提供足够的命令行参数，尝试从配置文件或Nacos读取（保持向后兼容）
	
	if (setDbParamNum >= 5)
	{
		// 已通过命令行传入足够的数据库参数，直接使用命令行参数
		cout << "Database config loaded from command line parameters." << endl;
	}
	else
	{
		// 命令行参数不足，尝试从配置文件或Nacos读取
		YAML::Node node;
		bool configLoaded = false;
		
#ifdef LINUX
		// ========== Linux平台配置读取策略 ==========
		// 策略1：如果提供了Nacos参数，优先从Nacos获取配置（原有逻辑，保持向后兼容）
		// 策略2：如果未提供Nacos参数或Nacos配置获取失败，则从本地YAML文件读取（回退机制）
		
		if (!nacosAddr.empty() && !nacosNs.empty())
		{
			// 尝试从Nacos获取配置（原有逻辑，保持向后兼容）
			try {
				NacosClient nacosClient(nacosAddr, nacosNs);
				node = nacosClient.getConfig("data-source.yaml");
				// 检查Nacos配置是否有效
				if (!node.IsNull())
				{
					YamlHelper yaml;
					std::string dbUrl = yaml.getString(&node, "spring.datasource.url");
					if (!dbUrl.empty())
					{
						configLoaded = true;
						cout << "Database config loaded from Nacos successfully." << endl;
					}
				}
			}
			catch (...) {
				// Nacos配置获取失败，继续尝试本地文件
				cout << "Failed to load config from Nacos, trying local YAML file..." << endl;
			}
		}
		
		// 如果Nacos配置不可用，回退到本地YAML文件
		if (!configLoaded)
		{
			try {
				// 使用智能路径查找函数，自动尝试多个可能的路径位置
				std::string configPath = findConfigFile(argc, argv);
				node = YAML::LoadFile(configPath);
				if (!node.IsNull())
				{
					YamlHelper yaml;
					std::string dbUrl = yaml.getString(&node, "spring.datasource.url");
					if (!dbUrl.empty())
					{
						configLoaded = true;
						cout << "Database config loaded from local YAML file: " << configPath << endl;
					}
				}
			}
			catch (const std::exception& e) {
				// 配置文件读取失败，给出明确的错误提示
				cout << "\n=== ERROR: Database configuration is required ===" << endl;
				cout << "Please provide database parameters via command line:" << endl;
				cout << "\nUsage:" << endl;
				cout << "  " << (argc > 0 ? argv[0] : "app") << " du=<username> dp=<password> dn=<database> dh=<host> dP=<port> [dm=<maxSize>] [sp=<serverPort>]" << endl;
				cout << "\nExample:" << endl;
				cout << "  " << (argc > 0 ? argv[0] : "app") << " du=root dp=123456 dn=test dh=localhost dP=3306 dm=25 sp=8090" << endl;
				cout << "\nRequired Parameters:" << endl;
				cout << "  du: database username" << endl;
				cout << "  dp: database password" << endl;
				cout << "  dn: database name" << endl;
				cout << "  dh: database host" << endl;
				cout << "  dP: database port" << endl;
				cout << "\nOptional Parameters:" << endl;
				cout << "  dm: connection pool max size (default: 25)" << endl;
				cout << "  sp: server port (default: 8090)" << endl;
				cout << "==================================================\n" << endl;
				configLoaded = false;
			}
		}
		
		// 解析配置信息（从Nacos或本地文件）
		if (configLoaded && !node.IsNull())
		{
			YamlHelper yaml;
			std::string dbUrl = yaml.getString(&node, "spring.datasource.url");
			if (dbUrl != "")
			{
				// 解析数据库连接字符串
				yaml.parseDbConnUrl(dbUrl, &dbHost, &dbPort, &dbName);
				// 获取数据库用户名和密码（命令行参数优先，如果未提供则使用配置文件中的值）
				dbUsername = dbUsername == "" ? yaml.getString(&node, "spring.datasource.username") : dbUsername;
				dbPassword = dbPassword == "" ? yaml.getString(&node, "spring.datasource.password") : dbPassword;
				dbMax = dbMax == -1 ? atoi(yaml.getString(&node, "spring.datasource.druid.max-active").c_str()) : dbMax;
			}
		}
		else if (!configLoaded)
		{
			// 配置读取失败，且命令行参数不足，退出程序
			cout << "ERROR: Unable to load database configuration. Application will exit." << endl;
			exit(1);
		}
#else
		// Windows平台：尝试从本地配置文件读取（保持向后兼容）
		try {
			std::string configPath = findConfigFile(argc, argv);
			node = YAML::LoadFile(configPath);
			if (!node.IsNull())
			{
				YamlHelper yaml;
				std::string dbUrl = yaml.getString(&node, "spring.datasource.url");
				if (!dbUrl.empty())
				{
					configLoaded = true;
					cout << "Database config loaded from local YAML file: " << configPath << endl;
				}
			}
		}
		catch (const std::exception& e) {
			// 配置文件读取失败，给出明确的错误提示
			cout << "\n=== ERROR: Database configuration is required ===" << endl;
			cout << "Please provide database parameters via command line:" << endl;
			cout << "\nUsage:" << endl;
			cout << "  " << (argc > 0 ? argv[0] : "app") << " du=<username> dp=<password> dn=<database> dh=<host> dP=<port> [dm=<maxSize>] [sp=<serverPort>]" << endl;
			cout << "\nExample:" << endl;
			cout << "  " << (argc > 0 ? argv[0] : "app") << " du=root dp=123456 dn=test dh=localhost dP=3306 dm=25 sp=8090" << endl;
			cout << "==================================================\n" << endl;
			configLoaded = false;
		}
		
		// 解析配置信息（从本地文件）
		if (configLoaded && !node.IsNull())
		{
			YamlHelper yaml;
			std::string dbUrl = yaml.getString(&node, "spring.datasource.url");
			if (dbUrl != "")
			{
				// 解析数据库连接字符串
				yaml.parseDbConnUrl(dbUrl, &dbHost, &dbPort, &dbName);
				// 获取数据库用户名和密码（命令行参数优先，如果未提供则使用配置文件中的值）
				dbUsername = dbUsername == "" ? yaml.getString(&node, "spring.datasource.username") : dbUsername;
				dbPassword = dbPassword == "" ? yaml.getString(&node, "spring.datasource.password") : dbPassword;
				dbMax = dbMax == -1 ? atoi(yaml.getString(&node, "spring.datasource.druid.max-active").c_str()) : dbMax;
			}
		}
		else if (!configLoaded)
		{
			// 配置读取失败，且命令行参数不足，退出程序
			cout << "ERROR: Unable to load database configuration. Application will exit." << endl;
			exit(1);
		}
#endif
	}

	// 记录服务器配置到内存中方便使用
	ServerInfo::getInstance().setServerPort(serverPort);
	ServerInfo::getInstance().setDbUsername(dbUsername);
	ServerInfo::getInstance().setDbPassword(dbPassword);
	ServerInfo::getInstance().setDbName(dbName);
	ServerInfo::getInstance().setDbHost(dbHost);
	ServerInfo::getInstance().setDbPort(dbPort);
	ServerInfo::getInstance().setDbMax(dbMax);
#ifdef LINUX
	ServerInfo::getInstance().setNacosAddr(nacosAddr);
	ServerInfo::getInstance().setNacosNs(nacosNs);
	ServerInfo::getInstance().setRegIp(regIp);
	ServerInfo::getInstance().setServiceName(serviceName);
#endif
}

int main(int argc, char* argv[]) {
	// 服务器参数初始化
	parseServerArgs(argc, argv);

#ifndef _RELEASE_DOC_
	// 初始数据库连接
	bool initConnPool = DbInit::initDbPool(DBConfig(
		ServerInfo::getInstance().getDbUsername(),
		ServerInfo::getInstance().getDbPassword(),
		ServerInfo::getInstance().getDbName(),
		ServerInfo::getInstance().getDbHost(),
		ServerInfo::getInstance().getDbPort(),
		ServerInfo::getInstance().getDbMax()));
	if (!initConnPool) return -1;
#endif

#ifdef LINUX
	// 创建Nacos客户端对象
	NacosClient nacosClient(
		ServerInfo::getInstance().getNacosAddr(),
		ServerInfo::getInstance().getNacosNs());

	// 注册服务
	if (!ServerInfo::getInstance().getServiceName().empty() && !ServerInfo::getInstance().getRegIp().empty())
	{
		nacosClient.registerInstance(
			ServerInfo::getInstance().getRegIp(),
			atoi(ServerInfo::getInstance().getServerPort().c_str()),
			ServerInfo::getInstance().getServiceName());
	}
#endif

	// 启动HTTP服务器
	HttpServer::startServer(ServerInfo::getInstance().getServerPort(),
		[=](Endpoints* doc, HttpRouter* router) {
			Router(doc, router).initRouter();
		},
		[](std::shared_ptr<AbstractComponentReg>* o) {
			*o = std::make_shared<OtherComponent>();
		});

#ifndef _RELEASE_DOC_
	// 释放数据库连接
	DbInit::releasePool();
#endif

#ifdef LINUX
	// 反注册服务
	if (!ServerInfo::getInstance().getServiceName().empty() && !ServerInfo::getInstance().getRegIp().empty())
	{
		nacosClient.deregisterInstance(
			ServerInfo::getInstance().getRegIp(),
			atoi(ServerInfo::getInstance().getServerPort().c_str()),
			ServerInfo::getInstance().getServiceName());
	}
#endif
	return 0;
}
