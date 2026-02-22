#pragma once
#ifndef  _RECORD_DO_H_
#define _RECORD_DO_H_

#include "../DoInclude.h"

/**
 * 单据记录DO
 */

class RecordDO : public BaseDO
{
	// 单据记录唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	// 单据类型
	MYSQL_SYNTHESIZE(string, type, Type);
	// 关联单据
	MYSQL_SYNTHESIZE(string, source, Source);
	// 事件时间
	MYSQL_SYNTHESIZE(string, time, Time);
	// 事件用户
	MYSQL_SYNTHESIZE(string, user, User);
	// 事件内容
	MYSQL_SYNTHESIZE(string, info, Info);

public:
	RecordDO("record") : BaseDO("record")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时非NULL的字段
		MYSQL_ADD_FIELD_NULLABLE("type", "s", type, false);
		MYSQL_ADD_FIELD_NULLABLE("source", "s", source, false);
		MYSQL_ADD_FIELD_NULLABLE("time", "s", time, false);
		MYSQL_ADD_FIELD_NULLABLE("user", "s", user, false);
		MYSQL_ADD_FIELD_NULLABLE("info", "s", info, false);
	}
};

typedef std::shared_ptr<RecordDO> PtrRecordDO;


#endif // ! _RECORD_DO_H_
