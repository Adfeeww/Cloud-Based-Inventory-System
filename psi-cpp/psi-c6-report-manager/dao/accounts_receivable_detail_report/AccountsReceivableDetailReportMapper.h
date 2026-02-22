#pragma once

#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_MAPPER_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_MAPPER_

#include "Mapper.h"
#include "../../domain/do/accounts_receivable_detail_report/AccountsReceivableDetailReportDO.h"

/**
 * 应收账款明细表字段匹配映射（与DO字段顺序、SQL查询字段顺序严格对齐）
 */
class AccountsReceivableDetailReportMapper : public Mapper<AccountsReceivableDetailReportViewDO>
{
public:
	AccountsReceivableDetailReportViewDO mapper(ResultSet* resultSet) const override
	{
		AccountsReceivableDetailReportViewDO data;
		data.setId(resultSet->getString(1));
		data.setCustomer(resultSet->getString(2));
		if (resultSet->getInt(3) == 0) data.setType("SalesOrder");//sell销售单 ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type0")
		else if (resultSet->getInt(3) == 1) data.setType("SalesReturnOrder");//sre销售退货单 ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type1")
		else if (resultSet->getInt(3) == 2) data.setType("PaymentReceipt");//imy收款单 ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type2")
		else data.setType("OtherIncomeReceipt");//ice其它收入单 ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type3")
		data.setFrame(resultSet->getString(4));
		data.setTime(resultSet->getString(5));
		data.setNumber(resultSet->getString(6));
		data.setAddReceivable(resultSet->getDouble(7));
		data.setAddAdvance(resultSet->getDouble(8));
		data.setArBalance(resultSet->getDouble(9));
		data.setData(resultSet->getString(10));
		
		return data;
	}
};

/**
 * 应收账款明细表字段匹配映射-创建智能指针对象
 */
class PtrAccountsReceivableDetailReportMapper : public Mapper<PtrAccountsReceivableDetailReportViewDO>
{
public:
	PtrAccountsReceivableDetailReportViewDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<AccountsReceivableDetailReportViewDO>();
		data->setId(resultSet->getString(1));
		data->setCustomer(resultSet->getString(2));
		if (resultSet->getInt(3) == 0) data->setType("type0");//未出库 ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type0")
		else data->setType("type1");//关闭 ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type1")
		data->setFrame(resultSet->getString(4));
		data->setTime(resultSet->getString(5));
		data->setNumber(resultSet->getString(6));
		data->setAddReceivable(resultSet->getDouble(7));
		data->setAddAdvance(resultSet->getDouble(8));
		data->setArBalance(resultSet->getDouble(9));
		data->setData(resultSet->getString(10));
		
		return data;
	}
};

#endif // _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_MAPPER_