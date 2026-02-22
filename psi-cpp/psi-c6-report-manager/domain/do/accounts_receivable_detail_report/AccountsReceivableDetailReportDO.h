#pragma once
#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DO_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DO_
#include "../DoInclude.h"

/**
 * 应收账款明细表数据模型
 */
class AccountsReceivableDetailReportViewDO :public BaseDO
{
	// 应收账款明细唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	//1客户
	MYSQL_SYNTHESIZE(string, customer, Customer);
	//2单据类型
	MYSQL_SYNTHESIZE(string, type, Type);
	//3所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	//4单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	//5单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	//6增加应收款
	MYSQL_SYNTHESIZE(double, addReceivable, AddReceivable);
	//7增加预收款
	MYSQL_SYNTHESIZE(double, addAdvance, AddAdvance);
	//8应收款余额
	MYSQL_SYNTHESIZE(double, arBalance, ArBalance);
	//9备注
	MYSQL_SYNTHESIZE(string, data, Data);

public:
	AccountsReceivableDetailReportViewDO() : BaseDO("imy")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时 NOT NULL 的字段（__NULL_ABLE__=false）
		MYSQL_ADD_FIELD_NULLABLE("customer", "s", customer, false);
		MYSQL_ADD_FIELD_NULLABLE("type", "s", type, false);
		MYSQL_ADD_FIELD_NULLABLE("frame", "s", frame, false);
		MYSQL_ADD_FIELD_NULLABLE("time", "dt", time, false);
		MYSQL_ADD_FIELD_NULLABLE("number", "s", number, false);
		MYSQL_ADD_FIELD_NULLABLE("addReceivable", "d", addReceivable, false); // 增加应收款
		MYSQL_ADD_FIELD_NULLABLE("addAdvance", "d", addAdvance, false); // 增加预收款
		MYSQL_ADD_FIELD_NULLABLE("arBalance", "d", arBalance, false); // 应收款余额

		// 建表时允许为NULL的字段（__NULL_ABLE__=true）
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true); // 备注
	}
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<AccountsReceivableDetailReportViewDO> PtrAccountsReceivableDetailReportViewDO;

#endif // _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DO_