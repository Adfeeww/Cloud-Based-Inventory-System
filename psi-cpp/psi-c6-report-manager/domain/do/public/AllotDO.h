#pragma once
/*
CREATE TABLE `allot` (
  `id` varchar(32) NOT NULL,
  `frame` varchar(32) NOT NULL DEFAULT '0' COMMENT '所属组织',
  `time` datetime NOT NULL COMMENT '单据时间',
  `number` varchar(32) NOT NULL COMMENT '单据编号',
  `total` decimal(16,4) NOT NULL COMMENT '单据金额',
  `people` varchar(32) DEFAULT NULL COMMENT '关联人员',
  `file` text COMMENT '单据附件',
  `data` varchar(256) DEFAULT NULL COMMENT '备注信息',
  `more` text COMMENT '扩展信息',
  `examine` tinyint(1) NOT NULL COMMENT '审核状态[0:未审核|1:已审核]',
  `user` varchar(32) NOT NULL COMMENT '制单人',
  PRIMARY KEY (`id`),
  KEY `frame` (`frame`),
  KEY `time` (`time`),
  KEY `examine` (`examine`),
  KEY `people` (`people`),
  KEY `user` (`user`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8 COMMENT='转账单';
*/
#ifndef _ALLOTDO_H_
#define _ALLOTDO_H_

#include "../DoInclude.h"

class AllotDO : public BaseDO
{
	//转账单唯一标识符
	MYSQL_SYNTHESIZE(std::string, id, Id);
	//所属组织
	MYSQL_SYNTHESIZE(std::string, frame, Frame);
	//单据时间
	MYSQL_SYNTHESIZE(std::string, time, Time);
	//单据编号
	MYSQL_SYNTHESIZE(std::string, number, Number);
	//单据金额
	MYSQL_SYNTHESIZE(double, total, Total);
	//关联人员
	MYSQL_SYNTHESIZE(std::string, people, People);
	//单据附件
	MYSQL_SYNTHESIZE(std::string, file, File);
	//备注信息
	MYSQL_SYNTHESIZE(std::string, data, Data);
	//扩展信息
	MYSQL_SYNTHESIZE(std::string, more, More);
	//审核状态[0:未审核|1:已审核]
	MYSQL_SYNTHESIZE(int, examine, Examine);
	//制单人
	MYSQL_SYNTHESIZE(std::string, user, User);
public:
	AllotDO() : BaseDO("allot")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("frame", "s", frame);
		MYSQL_ADD_FIELD("time", "s", time);
		MYSQL_ADD_FIELD("number", "s", number);
		MYSQL_ADD_FIELD("total", "d", total);
		MYSQL_ADD_FIELD_NULLABLE("people", "s", people, true);
		MYSQL_ADD_FIELD_NULLABLE("file", "s", file, true);
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true);
		MYSQL_ADD_FIELD_NULLABLE("more", "s", more, true);
		MYSQL_ADD_FIELD("examine", "i", examine);
		MYSQL_ADD_FIELD("user", "s", user);
	}
};



// 定义一个智能指针别名方便使用
typedef std::shared_ptr<AllotDO> AllotPtr;

#endif //_ALLOTDO_H_