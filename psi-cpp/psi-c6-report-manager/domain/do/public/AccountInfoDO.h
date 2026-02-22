#pragma once
/*
CREATE TABLE `account_info` (
  `id` varchar(32) NOT NULL,
  `pid` varchar(32) NOT NULL COMMENT '所属账户',
  `type` varchar(32) NOT NULL COMMENT '单据类型',
  `class` varchar(32) NOT NULL COMMENT '所属类',
  `time` datetime NOT NULL COMMENT '单据时间',
  `direction` tinyint(1) NOT NULL COMMENT '方向[0:出|1:入]',
  `money` decimal(16,4) NOT NULL COMMENT '金额',
  PRIMARY KEY (`id`),
  KEY `pid` (`pid`),
  KEY `class` (`class`),
  KEY `time` (`time`),
  KEY `direction` (`direction`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8 COMMENT='资金详情';
*/

#ifndef ACCOUNTINFODO_H
#define ACCOUNTINFODO_H

#include "../DoInclude.h"


class AccountInfoDO : public BaseDO
{
	//文件唯一标识符
	MYSQL_SYNTHESIZE(std::string, id, Id);
	//所属账户
	MYSQL_SYNTHESIZE(std::string, pid, Pid);
	//单据类型
	MYSQL_SYNTHESIZE(std::string, type, Type);
	//所属类
	MYSQL_SYNTHESIZE(std::string, class, Class);
	//单据时间
	MYSQL_SYNTHESIZE(std::string, time, Time);
	//方向[0:出|1:入]
	MYSQL_SYNTHESIZE(int, direction, Direction);
	//金额
	MYSQL_SYNTHESIZE(double, money, Money);
public:
	AccountInfoDO() : BaseDO("account_info")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("pid", "s", pid);
		MYSQL_ADD_FIELD("type", "s", type);
		MYSQL_ADD_FIELD("class", "s", class);
		MYSQL_ADD_FIELD("time", "s", time);
		MYSQL_ADD_FIELD("direction", "i", direction);
		MYSQL_ADD_FIELD("money", "d", money);
	}
};


//"
// 定义一个智能指针别名方便使用
typedef std::shared_ptr<AccountInfoDO> AccountInfoDOPtr;


#endif // ACCOUNTINFODO_H