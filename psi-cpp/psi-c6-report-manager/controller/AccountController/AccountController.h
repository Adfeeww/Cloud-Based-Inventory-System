#pragma once

/*

*/
#ifndef _ACCOUNT_CONTROLLER_H_
#define _ACCOUNT_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "ApiHelper.h"
#include "domain/query/Account/AccountQuery.h"
#include "domain/vo/Account/AccountVO.h"
#include"domain/dto/Account/AccountDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

/**
 * 文件操作示例接口
 */
class AccountController : public oatpp::web::server::api::ApiController
{
	// 定义控制器访问入口
	API_ACCESS_DECLARE(AccountController);
public://定义接口
	// 定义查询所有用户信息接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("Account.query-all.summary"), queryAllAccount, AccountQuery, AccountPageJsonVO::Wrapper, ZH_WORDS_GETTER("Account.tag"));
	// 定义查询所有用户信息接口端点
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/Account/query-all", queryAllAccount, AccountQuery, executeQueryAll(query));

	// 3.1 导出接口描述 导出全部不分页
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("Account.export.summary"),
		AccountXlsx,
		AccountQuery,
		Void,
		ZH_WORDS_GETTER("Account.tag")
	);

	// 3.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/Acoount/export.xlsx",
		AccountXlsx,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(query, AccountQuery, queryParams)
		// 注意：宏参数之间用逗号分隔，最后一项不要加分号
		// 执行函数调用需放在宏展开体内
		return executeExportAccount(query);
	);



private: // 定义接口执行函数
	// 查询所有
	AccountPageJsonVO::Wrapper executeQueryAll(const AccountQuery::Wrapper& AccountQuery);
	// 导出.xlsx文件
	std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> executeExportAccount(const AccountQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController)

#undef API_TAG

#endif // !_AccountCONTROLLER_H_
