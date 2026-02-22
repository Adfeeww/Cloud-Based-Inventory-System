#pragma once
#ifndef _INCOMESTATEMENT_DO_
#define _INCOMESTATEMENT_DO_
#include"../DoInclude.h"
class IncomeStatementViewDO :public BaseDO
{
	//编号
	MYSQL_SYNTHESIZE(string, id, Id);
	//序号
	MYSQL_SYNTHESIZE(string, serial_number, Serial_number);
	//项目
	MYSQL_SYNTHESIZE(string, item, Item);
	//金额
	MYSQL_SYNTHESIZE(double, amount, Amount);
public:
	//构造函数
	IncomeStatementViewDO() : BaseDO(std::string("")) {}
};
typedef std::shared_ptr<IncomeStatementViewDO> IncomeStatementViewDOPtr;
#endif