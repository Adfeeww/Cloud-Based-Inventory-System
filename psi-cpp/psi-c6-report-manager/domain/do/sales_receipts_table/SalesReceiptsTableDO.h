#pragma once

#ifndef _SALESRECEIPTSTABLEDO_
#define _SALESRECEIPTSTABLEDO_

#include "../DoInclude.h"

class SalesReceiptsTableDO : public BaseDO
{
	// 单据类型、所属组织、客户、单据时间、单据编号、单据金额、实际金额、单据收款、应收款余额、收款率、核销状态、备注信息
	MYSQL_SYNTHESIZE(string, type, Type);
	MYSQL_SYNTHESIZE(string, frame, Frame);
	MYSQL_SYNTHESIZE(string, customer, Customer);
	MYSQL_SYNTHESIZE(string, time, Time);
	MYSQL_SYNTHESIZE(string, number, Number);
	MYSQL_SYNTHESIZE(double, total, Total);
	MYSQL_SYNTHESIZE(double, actual, Actual);
	MYSQL_SYNTHESIZE(double, money, Money);
	MYSQL_SYNTHESIZE(double, balance, Balance);
	MYSQL_SYNTHESIZE(double, rate, Rate);
	MYSQL_SYNTHESIZE(string, nucleus, Nucleus);
	MYSQL_SYNTHESIZE(string, data, Data);

public:
	SalesReceiptsTableDO(): BaseDO("sales_receipts_table")
	{
		MYSQL_ADD_FIELD("type", "s", type);
		MYSQL_ADD_FIELD("frame", "s", frame);
		MYSQL_ADD_FIELD("customer", "s", customer);
		MYSQL_ADD_FIELD("time", "s", time);
		MYSQL_ADD_FIELD("number", "s", number);
		MYSQL_ADD_FIELD("total", "d", total);
		MYSQL_ADD_FIELD("actual", "d", actual);
		MYSQL_ADD_FIELD("money", "d", money);
		MYSQL_ADD_FIELD("balance", "d", balance);
		MYSQL_ADD_FIELD("rate", "d", rate);
		MYSQL_ADD_FIELD("nucleus", "s", nucleus);
		MYSQL_ADD_FIELD("data", "s", data);

	}
};

#endif // !_SALESRECEIPTSTABLEDO_
