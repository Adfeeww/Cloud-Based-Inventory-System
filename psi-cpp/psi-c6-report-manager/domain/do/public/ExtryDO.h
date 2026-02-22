#pragma once

#ifndef _EXTRYDO_
#define _EXTRYDO_

#include "../DoInclude.h"

// 其它出库单
class ExtryDO : public BaseDO
{
	MYSQL_SYNTHESIZE(string, id, Id);                    // 主键ID
	MYSQL_SYNTHESIZE(string, customer, Customer);        // 客户
	MYSQL_SYNTHESIZE(string, frame, Frame);              // 所属组织
	MYSQL_SYNTHESIZE(string, time, Time);                // 单据时间
	MYSQL_SYNTHESIZE(string, number, Number);            // 单据编号
	MYSQL_SYNTHESIZE(int, type, Type);                   // 单据类型[0:其它出库单|1:盘亏单]
	MYSQL_SYNTHESIZE(double, total, Total);              // 单据成本
	MYSQL_SYNTHESIZE(double, cost, Cost);                // 单据费用
	MYSQL_SYNTHESIZE(string, people, People);            // 关联人员
	MYSQL_SYNTHESIZE(string, logistics, Logistics);      // 物流信息
	MYSQL_SYNTHESIZE(string, file, File);                // 单据附件
	MYSQL_SYNTHESIZE(string, data, Data);                // 备注信息
	MYSQL_SYNTHESIZE(string, more, More);                // 扩展信息
	MYSQL_SYNTHESIZE(int, examine, Examine);          // 审核状态[0:未审核|1:已审核]
	MYSQL_SYNTHESIZE(int, cse, Cse);                  // 费用状态[0:未结算|1:部分结算|2:已结算|3:无需结算]
	MYSQL_SYNTHESIZE(int, check, Check);              // 核对状态[0:未核对|1:已核对]
	MYSQL_SYNTHESIZE(string, user, User);                // 制单人

public:
	ExtryDO() : BaseDO("extry")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("customer", "s", customer);
		MYSQL_ADD_FIELD("frame", "s", frame);
		MYSQL_ADD_FIELD("time", "s", time);
		MYSQL_ADD_FIELD("number", "s", number);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("total", "d", total);
		MYSQL_ADD_FIELD("cost", "d", cost);
		MYSQL_ADD_FIELD("people", "s", people);
		MYSQL_ADD_FIELD("logistics", "s", logistics);
		MYSQL_ADD_FIELD("file", "s", file);
		MYSQL_ADD_FIELD("data", "s", data);
		MYSQL_ADD_FIELD("more", "s", more);
		MYSQL_ADD_FIELD("examine", "i", examine);
		MYSQL_ADD_FIELD("cse", "i", cse);
		MYSQL_ADD_FIELD("check", "i", check);
		MYSQL_ADD_FIELD("user", "s", user);
	}
};

#endif // !_EXTRYDO_
