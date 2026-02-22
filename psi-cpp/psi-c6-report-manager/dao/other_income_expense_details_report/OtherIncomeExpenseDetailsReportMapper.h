#pragma once

#ifndef _OTHER_INCOME_EXPENSE_DETAILS_REPORT_MAPPER_
#define _OTHER_INCOME_EXPENSE_DETAILS_REPORT_MAPPER_

#include "Mapper.h"
#include "../../domain/do/other_income_expense_details_report/OtherIncomeExpenseDetailsReportDO.h"

/**
 * 其他收支明细表字段匹配映射
 */
class OtherIncomeExpenseDetailsReportMapper : public Mapper<OtherIncomeExpenseDetailsReportViewDO>
{
public:
	OtherIncomeExpenseDetailsReportViewDO mapper(ResultSet* resultSet) const override
	{
		OtherIncomeExpenseDetailsReportViewDO data;
		data.setId(resultSet->getString(1));
		if (resultSet->getInt(2) == 0) data.setType("Other Income");//其它收入单 ZH_WORDS_GETTER("other_income_expense_details_report.ioce.type0")
		else data.setType("Other Expense");//其它支出单 ZH_WORDS_GETTER("other_income_expense_details_report.ioce.type1")
		data.setFrame(resultSet->getString(3));
		data.setContactUnit(resultSet->getString(4));
		data.setTime(resultSet->getString(5));
		data.setNumber(resultSet->getString(6));
		data.setIet(resultSet->getString(7));
		data.setIceTotal(resultSet->getDouble(8));
		data.setOceTotal(resultSet->getDouble(9));
		data.setAccount(resultSet->getString(10));
		data.setData(resultSet->getString(11));
		return data;
	}
};

/**
 * 其他收支明细表字段匹配映射-创建智能指针对象
 */
class PtrOtherIncomeExpenseDetailsReportMapper : public Mapper<PtrOtherIncomeExpenseDetailsReportViewDO>
{
public:
	PtrOtherIncomeExpenseDetailsReportViewDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<OtherIncomeExpenseDetailsReportViewDO>();
		data->setId(resultSet->getString(1));
		if (resultSet->getInt(2) == 0) data->setType("Other Income");//其他收入单
		else data->setType("Other Expense");//其他支出单
		data->setFrame(resultSet->getString(3));
		data->setContactUnit(resultSet->getString(4));
		data->setTime(resultSet->getString(5));
		data->setNumber(resultSet->getString(6));
		data->setIet(resultSet->getString(7));
		data->setIceTotal(resultSet->getDouble(8));
		data->setOceTotal(resultSet->getDouble(9));
		data->setAccount(resultSet->getString(10));
		data->setData(resultSet->getString(11));
		return data;
	}
};

#endif // _OTHER_INCOME_EXPENSE_DETAILS_REPORT_MAPPER_