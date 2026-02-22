#pragma once

#ifndef _CASH_BANK_LIST_DTO_
#define _CASH_BANK_LIST_DTO_
#include "../../GlobalInclude.h"

#include "ApiHelper.h" 


#include OATPP_CODEGEN_BEGIN(DTO)

// 现金银行报表数据传输模型
class CashBankListDTO : public oatpp::DTO
{
    DTO_INIT(CashBankListDTO, DTO);

    // 账户名称
    API_DTO_FIELD_DEFAULT(String, accountName, ZH_WORDS_GETTER("cashBank.field.accountName"));

    // 单据类型
    API_DTO_FIELD_DEFAULT(String, type, ZH_WORDS_GETTER("cashBank.field.type"));

    // 所属组织
    API_DTO_FIELD_DEFAULT(String, frame, ZH_WORDS_GETTER("cashBank.field.frame"));

    // 往来单位
    API_DTO_FIELD_DEFAULT(String, businessEntity, ZH_WORDS_GETTER("cashBank.field.businessEntity"));

    // 单据时间
    API_DTO_FIELD_DEFAULT(String, time, ZH_WORDS_GETTER("cashBank.field.time"));

    // 单据编号
    API_DTO_FIELD_DEFAULT(String, number, ZH_WORDS_GETTER("cashBank.field.number"));

    // 收入
    API_DTO_FIELD_DEFAULT(Int64, income, ZH_WORDS_GETTER("cashBank.field.income"));

    // 支出
    API_DTO_FIELD_DEFAULT(Int64, outcome, ZH_WORDS_GETTER("cashBank.field.outcome"));

    // 账户余额
    API_DTO_FIELD_DEFAULT(Int64, balance, ZH_WORDS_GETTER("cashBank.field.balance"));

    // 制单人
    API_DTO_FIELD_DEFAULT(String, user, ZH_WORDS_GETTER("cashBank.field.user"));

    // 备注
    API_DTO_FIELD_DEFAULT(String, data, ZH_WORDS_GETTER("cashBank.field.data"));

    API_DTO_FIELD_DEFAULT(Int64, accountTotalIncome, ZH_WORDS_GETTER("cashBank.field.accountTotalIncome"));
    API_DTO_FIELD_DEFAULT(Int64, accountTotalOutcome, ZH_WORDS_GETTER("cashBank.field.accountTotalOutcome"));
    API_DTO_FIELD_DEFAULT(Int64, initial, ZH_WORDS_GETTER("cashBank.field.initial"));
};

// 现金银行报表分页数据传输模型
class CashBankListPageDTO : public PageDTO<CashBankListDTO::Wrapper>
{
    DTO_INIT(CashBankListPageDTO, PageDTO<CashBankListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CASH_BANK_LIST_DTO_