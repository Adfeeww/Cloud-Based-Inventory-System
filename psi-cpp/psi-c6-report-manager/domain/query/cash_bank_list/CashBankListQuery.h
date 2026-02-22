#pragma once

#ifndef _CASH_BANK_LIST_QUERY_
#define _CASH_BANK_LIST_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include "ApiHelper.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 现金银行报表分页查询对象
class CashBankListQuery : public PageQuery
{
    DTO_INIT(CashBankListQuery, PageQuery);

    // 客户
    API_DTO_FIELD_DEFAULT(String, customer, ZH_WORDS_GETTER("cashBank.query.customer"));

    // 供应商
    API_DTO_FIELD_DEFAULT(String, supplier, ZH_WORDS_GETTER("cashBank.query.supplier"));

    // 开始时间
    API_DTO_FIELD(String, startTime, ZH_WORDS_GETTER("cashBank.query.startTime"), false, "2024-01-01");

    // 结束时间
    API_DTO_FIELD(String, endTime, ZH_WORDS_GETTER("cashBank.query.endTime"), false, "2026-01-01");

    // 制单人
    API_DTO_FIELD_DEFAULT(String, user, ZH_WORDS_GETTER("cashBank.query.user"));

    // 资金账户
    API_DTO_FIELD_DEFAULT(String, accountName, ZH_WORDS_GETTER("cashBank.query.accountName"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CASH_BANK_LIST_QUERY_