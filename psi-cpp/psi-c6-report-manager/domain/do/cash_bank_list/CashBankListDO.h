#pragma once
#ifndef _CASH_BANK_LIST_H_
#define _CASH_BANK_LIST_H_
#include "../DoInclude.h"
/*
* 资金账户DO
*/
class CashBankListDO : public BaseDO
{
    // 账户名称
    MYSQL_SYNTHESIZE(string, accountName, AccountName);
    // 账户余额
    MYSQL_SYNTHESIZE(double, balance, Balance);

public:
    CashBankListDO() : BaseDO("account")
    {
        MYSQL_ADD_FIELD("name", "s", accountName);
        MYSQL_ADD_FIELD_NULLABLE("balance", "d", balance, false);
    }
};

typedef std::shared_ptr<CashBankListDO> PtrCashBankListDO;

/**
 * 资金账户视图DO（关联详情表、imy、omy等）
 */
class CashBankListViewDO : public CashBankListDO
{
    // 单据类型
    MYSQL_SYNTHESIZE(string, type, Type);
    // 所属组织
    MYSQL_SYNTHESIZE(string, frame, Frame);
    // 往来单位
    MYSQL_SYNTHESIZE(string, businessEntity, BusinessEntity);
    // 单据时间
    MYSQL_SYNTHESIZE(string, time, Time);
    // 单据编号
    MYSQL_SYNTHESIZE(string, number, Number);
    MYSQL_SYNTHESIZE(double, income, Income);
    MYSQL_SYNTHESIZE(double, outcome, Outcome);

    // 制单人
    MYSQL_SYNTHESIZE(string, user, User);
    // 备注
    MYSQL_SYNTHESIZE(string, data, Data);
    MYSQL_SYNTHESIZE(double, accountTotalIncome, AccountTotalIncome);
    MYSQL_SYNTHESIZE(double, accountTotalOutcome, AccountTotalOutcome);
    MYSQL_SYNTHESIZE(double, initial, Initial);
};

typedef std::shared_ptr<CashBankListViewDO> PtrCashBankListViewDO;

#endif // !_CASH_BANK_LIST_H_
