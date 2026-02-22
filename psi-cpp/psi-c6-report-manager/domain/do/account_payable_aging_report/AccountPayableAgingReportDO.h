#pragma once

#ifndef ACCOUNT_PAYABLE_AGING_REPORT_DO_H
#define ACCOUNT_PAYABLE_AGING_REPORT_DO_H

#include "../DoInclude.h"

/**
 * 应付账款明细表视图类
 */
class AccountPayableAgingReportViewDO : public BaseDO
{
	// 客户
	MYSQL_SYNTHESIZE(string, customer_name, CustomerName);
	// 单据类型
	MYSQL_SYNTHESIZE(string, category, Category);
	// 所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	// 单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	// 单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	// 增加应收款
	MYSQL_SYNTHESIZE(double, cw, Cw);
	// 增加预付款
	MYSQL_SYNTHESIZE(double, pia, Pia);
	// 应收款余额
	MYSQL_SYNTHESIZE(double, balance, Balance);
	// 备注信息
	MYSQL_SYNTHESIZE(string, data, Data);

public:
	// 构造函数
	AccountPayableAgingReportViewDO() : BaseDO(std::string("")) {}
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<AccountPayableAgingReportViewDO> AccountPayableAgingReportViewDOPtr;

#endif // ACCOUNT_PAYABLE_AGING_REPORT_DO_H