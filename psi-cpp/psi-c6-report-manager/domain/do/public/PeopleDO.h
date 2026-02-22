#pragma once
#ifndef _PEOPLE_DO_H_ 
#define _PEOPLE_DO_H_
#include "../DoInclude.h"

/**
 * 人员管理DO
 */

class PeopleDO : public BaseDO 
{
	// 人员管理唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	// 人员名称
	MYSQL_SYNTHESIZE(string, name, Name);
	// 拼音信息
	MYSQL_SYNTHESIZE(string, py, Py);
	// 人员编号
	MYSQL_SYNTHESIZE(string, number, Number);
	// 所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	// 人员性别[0:女|1:男]
	MYSQL_SYNTHESIZE(int, sex, Sex);
	// 联系电话
	MYSQL_SYNTHESIZE(string, tel, Tel);
	// 联系地址
	MYSQL_SYNTHESIZE(string, add, Add);
	// 身份证号
	MYSQL_SYNTHESIZE(string, card, Card);
	// 备注信息
	MYSQL_SYNTHESIZE(string, data, Data);
	// 扩展信息
	MYSQL_SYNTHESIZE(string, more, More);

public:
	PeopleDO("people") : BaseDO("people")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时非NULL的字段
		MYSQL_ADD_FIELD_NULLABLE("name", "s", name, false);
		MYSQL_ADD_FIELD_NULLABLE("py", "s", py, false);
		MYSQL_ADD_FIELD_NULLABLE("number", "s", number, false);
		MYSQL_ADD_FIELD_NULLABLE("frame", "s", frame, false);
		MYSQL_ADD_FIELD_NULLABLE("sex", "i", sex, false);
		MYSQL_ADD_FIELD_NULLABLE("tel", "s", tel, false);
		// 建表时允许为NULL的字段
		MYSQL_ADD_FIELD_NULLABLE("add", "s", add, true);
		MYSQL_ADD_FIELD_NULLABLE("card", "s", card, true);
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true);
		MYSQL_ADD_FIELD_NULLABLE("more", "s", more, true);
	}
};

typedef std::shared_ptr<PeopleDO> PtrPeopleDO;

#endif // !_PEOPLE_DO_
