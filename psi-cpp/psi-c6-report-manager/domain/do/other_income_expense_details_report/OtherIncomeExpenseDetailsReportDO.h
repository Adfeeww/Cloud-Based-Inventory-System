#pragma once
#ifndef _OTHER_INCOME_EXPENSE_DETAILS_REPORT_DO_
#define _OTHER_INCOME_EXPENSE_DETAILS_REPORT_DO_
#include "../DoInclude.h"

/**
 * 其他收支明细表数据模型
 */
class OtherIncomeExpenseDetailsReportViewDO :public BaseDO
{
	// 其他收支明细唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	//1单据类型 0其他收入单 1其他支出单
	MYSQL_SYNTHESIZE(string, type, Type);
	//2所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	//3往来单位
	MYSQL_SYNTHESIZE(string, contactUnit, ContactUnit);
	//4单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	//5单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	//6收支类别 有所有已有的收支类别供选择
	MYSQL_SYNTHESIZE(string, iet, Iet);
	//7收入Int32够吗改Float64？
	MYSQL_SYNTHESIZE(double, iceTotal, IceTotal);
	//8支出Int32够吗改Float64？
	MYSQL_SYNTHESIZE(double, oceTotal, OceTotal);
	//9结算账户
	MYSQL_SYNTHESIZE(string, account, Account);
	//10备注信息
	MYSQL_SYNTHESIZE(string, data, Data);

public:
	OtherIncomeExpenseDetailsReportViewDO() : BaseDO("ice")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时 NOT NULL 的字段（__NULL_ABLE__=false）
		MYSQL_ADD_FIELD_NULLABLE("frame", "s", frame, false);
		MYSQL_ADD_FIELD_NULLABLE("time", "dt", time, false);
		MYSQL_ADD_FIELD_NULLABLE("number", "s", number, false);
		MYSQL_ADD_FIELD_NULLABLE("account", "s", account, false);

		MYSQL_ADD_FIELD_NULLABLE("iet", "s", iet, false);
		// 建表时允许为NULL的字段（__NULL_ABLE__=true）
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true);

		//表没有这些字段，自定义的
		MYSQL_ADD_FIELD_NULLABLE("type", "i", type, false);
		MYSQL_ADD_FIELD_NULLABLE("iceTotal", "d", iceTotal, false);
		MYSQL_ADD_FIELD_NULLABLE("oceTotal", "d", oceTotal, false);
		MYSQL_ADD_FIELD_NULLABLE("contactUnit", "s", contactUnit, true);
	}
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<OtherIncomeExpenseDetailsReportViewDO> PtrOtherIncomeExpenseDetailsReportViewDO;

#endif // _OTHER_INCOME_EXPENSE_DETAILS_REPORT_DO_