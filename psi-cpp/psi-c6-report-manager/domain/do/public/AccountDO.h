#pragma once
/*
CREATE TABLE `account` (
  `id` varchar(32) NOT NULL,
  `name` varchar(32) NOT NULL COMMENT '账户名称',
  `number` varchar(32) NOT NULL COMMENT '账户编号',
  `frame` varchar(32) NOT NULL DEFAULT '0' COMMENT '所属组织',
  `time` date NOT NULL COMMENT '余额日期',
  `initial` decimal(16,4) NOT NULL COMMENT '期初余额',
  `balance` decimal(16,4) DEFAULT '0.0000' COMMENT '账户余额',
  `data` varchar(256) DEFAULT NULL COMMENT '备注信息',
  PRIMARY KEY (`id`),
  KEY `frame` (`frame`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8 COMMENT='资金账户';
*/

#ifndef ACCOUNTDO_H
#define ACCOUNTDO_H

#include "../DoInclude.h"
class AccountDO : public BaseDO
{
	//文件唯一标识符
	MYSQL_SYNTHESIZE(std::string, id, Id);
	//账户名称
	MYSQL_SYNTHESIZE(std::string, name, Name);
	//账户编号
	MYSQL_SYNTHESIZE(std::string, number, Number);
	//所属组织
	MYSQL_SYNTHESIZE(std::string, frame, Frame);
	//余额日期
	MYSQL_SYNTHESIZE(std::string, time, Time);
	//期初余额
	MYSQL_SYNTHESIZE(double, initial, Initial);
	//账户余额
	MYSQL_SYNTHESIZE(double, balance, Balance);
	//备注信息
	MYSQL_SYNTHESIZE(std::string, data, Data);
public:
	AccountDO() : BaseDO("account")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD("number", "s", number);
		MYSQL_ADD_FIELD("frame", "s", frame);
		MYSQL_ADD_FIELD("time", "s", time);
		MYSQL_ADD_FIELD("initial", "d", initial);
		MYSQL_ADD_FIELD("balance", "d", balance);
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, false);
	}
};


//"
// 定义一个智能指针别名方便使用
typedef std::shared_ptr<AccountDO> AccountPtr;


#endif // ACCOUNTDO_H