#pragma once
#ifndef _CASH_BANK_LIST_MAPPER_
#define _CASH_BANK_LIST_MAPPER_

#include "Mapper.h"
#include "../../domain/do/cash_bank_list/CashBankListDO.h"

class CashBankListMapper : public Mapper<CashBankListViewDO>
{
public:
    CashBankListViewDO mapper(ResultSet* resultSet) const override
    {
        CashBankListViewDO data;
        data.setAccountName(resultSet->getString("accountName"));   // 账户名称
        data.setBalance(resultSet->getDouble("balance"));           // 账户余额
        data.setType(resultSet->getString("type"));                 // 单据类型
        data.setFrame(resultSet->getString("frame"));               // 所属组织
        data.setBusinessEntity(resultSet->getString("businessEntity")); // 往来单位
        data.setTime(resultSet->getString("time"));                 // 单据时间
        data.setNumber(resultSet->getString("number"));             // 单据编号
        data.setIncome(resultSet->getDouble("income"));                // 收入金额
        data.setOutcome(resultSet->getDouble("outcome"));           // 支出金额
        data.setUser(resultSet->getString("user"));                 // 制单人
        data.setData(resultSet->getString("data"));                 // 备注信息
        data.setAccountTotalIncome(resultSet->getDouble("accountTotalIncome"));
        data.setAccountTotalOutcome(resultSet->getDouble("accountTotalOutcome"));
        data.setInitial(resultSet->getDouble("initial"));
        return data;
    }
};

class PtrCashBankListMapper : public Mapper<PtrCashBankListViewDO>
{
public:
    PtrCashBankListViewDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<CashBankListViewDO>();
        data->setAccountName(resultSet->getString("accountName"));
        data->setBalance(resultSet->getDouble("balance"));
        data->setType(resultSet->getString("type"));
        data->setFrame(resultSet->getString("frame"));
        data->setBusinessEntity(resultSet->getString("businessEntity"));
        data->setTime(resultSet->getString("time"));
        data->setNumber(resultSet->getString("number"));
        data->setIncome(resultSet->getDouble("income"));
        data->setOutcome(resultSet->getDouble("outcome"));
        data->setUser(resultSet->getString("user"));
        data->setData(resultSet->getString("data"));
        data->setAccountTotalIncome(resultSet->getDouble("accountTotalIncome"));
        data->setAccountTotalOutcome(resultSet->getDouble("accountTotalOutcome"));
        data->setInitial(resultSet->getDouble("initial"));
        return data;
    }
};

#endif // !_CASH_BANK_LIST_MAPPER_