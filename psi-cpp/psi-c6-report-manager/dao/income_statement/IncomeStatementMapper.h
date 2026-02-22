#pragma once

#ifndef _INCOME_STATEMENT_WRAPPER_H_
#define _INCOME_STATEMENT_WRAPPER_H_

#include "Mapper.h"

#include "../../domain/do/income_statement/IncomeStatementDO.h"


/*
销售利润表字段匹配映射-创建智能指针对象
*/
class IncomeStatementWrapperPtr : public Mapper<IncomeStatementViewDOPtr>
{
public:
	IncomeStatementViewDOPtr mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<IncomeStatementViewDO>();
		data->setId(resultSet->getString("id"));
		data->setSerial_number(resultSet->getString("serial_number"));
		data->setItem(resultSet->getString("item"));
		data->setAmount(resultSet->getDouble("amount"));
		return data;
	}
};

#endif //_INCOME_STATEMENT_WRAPPER_H_