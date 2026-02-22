#pragma once

#ifndef _ACCOUNT_PAYABLE_AGING_REPORT_WRAPPER_H_
#define _ACCOUNT_PAYABLE_AGING_REPORT_WRAPPER_H_

#include "Mapper.h"

#include "../../domain/do/account_payable_aging_report/AccountPayableAgingReportDO.h"

/*
应付账款明细表字段匹配映射-创建智能指针对象
*/
class AccountPayableAgingReportWrapperPtr : public Mapper<AccountPayableAgingReportViewDOPtr>
{
public:
	AccountPayableAgingReportViewDOPtr mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<AccountPayableAgingReportViewDO>();
		data->setCustomerName(resultSet->getString("customer_name"));
		data->setCategory(resultSet->getString("category"));
		data->setFrame(resultSet->getString("frame"));
		data->setTime(resultSet->getString("time"));
		data->setNumber(resultSet->getString("number"));
		data->setCw(resultSet->getDouble("cw"));
		data->setPia(resultSet->getDouble("pia"));
		data->setBalance(resultSet->getDouble("balance"));
		data->setData(resultSet->getString("data"));
		return data;
	}
};

#endif //_ACCOUNT_PAYABLE_AGING_REPORT_WRAPPER_H_