#pragma once
#ifndef _SALESINCOMESTATEMENT_DO_
#define _SALESINCOMESTATEMENT_DO_
#include"../DoInclude.h"
class SalesIncomeStatementViewDO :public BaseDO
{
	//编号
	MYSQL_SYNTHESIZE(string, id, Id);
	//单据类型
	MYSQL_SYNTHESIZE(string, bill_type, Bill_type);
	//所属组织
	MYSQL_SYNTHESIZE(string, belonging_organization, Belonging_organization);
	//客户
	MYSQL_SYNTHESIZE(string, customer, Customer);
	//单据时间
	MYSQL_SYNTHESIZE(string, bill_time, Bill_time);
	//单据编号
	MYSQL_SYNTHESIZE(string, bill_number, Bill_number);
	//单据金额
	MYSQL_SYNTHESIZE(double, bill_amount, Bill_amount);
	//优惠金额
	MYSQL_SYNTHESIZE(double, discount_amount, Discount_amount);
	//实际金额
	MYSQL_SYNTHESIZE(double, actual_amount, Actual_amount);
	//成本
	MYSQL_SYNTHESIZE(double, cost, Cost);
	//毛利润
	MYSQL_SYNTHESIZE(double, gross_profit, Gross_profit);
	//毛利率
	MYSQL_SYNTHESIZE(double, gross_profit_margin, Gross_profit_margin);
	//单据费用
	MYSQL_SYNTHESIZE(double, bill_fee, Bill_fee);
	//净利润
	MYSQL_SYNTHESIZE(double, net_profit, Net_profit);
	//净利率
	MYSQL_SYNTHESIZE(double, net_profit_margin, Net_profit_margin);
	//核销金额
	MYSQL_SYNTHESIZE(double, write_off_amount, Write_off_amount);
	//核销状态
	MYSQL_SYNTHESIZE(string, write_off_status, Write_off_status);
	//制单人
	MYSQL_SYNTHESIZE(string, bill_preparer, Bill_preparer);
	//关联人员
	MYSQL_SYNTHESIZE(string, relevant_personnel, Relevant_personnel);
	//备注信息
	MYSQL_SYNTHESIZE(string, remark_information, Remark_information);
public:
	//构造函数
	SalesIncomeStatementViewDO() : BaseDO(std::string("")) {}
};
typedef std::shared_ptr<SalesIncomeStatementViewDO> SalesIncomeStatementViewDOPtr;
#endif