#pragma once

#ifndef _SALES_INCOME_STATEMENT_WRAPPER_H_
#define _SALES_INCOME_STATEMENT_WRAPPER_H_

#include "Mapper.h"

#include "../../domain/do/sales_income_statement/SalesIncomeStatementDO.h"


/*
销售利润表字段匹配映射-创建智能指针对象
*/
class SalesIncomeStatementWrapperPtr : public Mapper<SalesIncomeStatementViewDOPtr>
{
public:
	SalesIncomeStatementViewDOPtr mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<SalesIncomeStatementViewDO>();
		data->setId(resultSet->getString("id"));
		data->setBill_type(resultSet->getString("bill_type"));
		data->setBelonging_organization(resultSet->getString("belonging_organization"));
		data->setCustomer(resultSet->getString("customer"));
		data->setBill_time(resultSet->getString("bill_time"));
		data->setBill_number(resultSet->getString("bill_number"));
		data->setBill_amount(resultSet->getDouble("bill_amount"));
		data->setDiscount_amount(resultSet->getDouble("discount_amount"));
		data->setActual_amount(resultSet->getDouble("actual_amount"));
		data->setCost(resultSet->getDouble("cost"));
		data->setGross_profit(resultSet->getDouble("gross_profit"));
		data->setGross_profit_margin(resultSet->getDouble("gross_profit_margin"));
		data->setBill_fee(resultSet->getDouble("bill_fee"));
		data->setNet_profit(resultSet->getDouble("net_profit"));
		data->setNet_profit_margin(resultSet->getDouble("net_profit_margin"));
		data->setWrite_off_amount(resultSet->getDouble("write_off_amount"));
		data->setWrite_off_status(resultSet->getString("write_off_status"));
		data->setBill_preparer(resultSet->getString("bill_preparer"));
		data->setRelevant_personnel(resultSet->getString("relevant_personnel"));
		data->setRemark_information(resultSet->getString("remark_information"));
		return data;
	}
};

#endif //_SALES_INCOME_STATEMENT_WRAPPER_H_