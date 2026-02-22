#pragma once

#ifndef _CASH_BANK_LIST_VO_
#define _CASH_BANK_LIST_VO_

#include "../../GlobalInclude.h"
#include "../../dto/cash_bank_list/CashBankListDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 现金银行报表显示JsonVO,用于相应给客户端的Json对象
class CashBankListJsonVO : public JsonVO<CashBankListDTO::Wrapper>
{
	DTO_INIT(CashBankListJsonVO, JsonVO<CashBankListDTO::Wrapper>);
};

// 现金银行报表分页显示JsonVO，用于响应给客户端的Json对象
class CashBankListPageJsonVO : public JsonVO<CashBankListPageDTO::Wrapper>
{
	DTO_INIT(CashBankListPageJsonVO, JsonVO<CashBankListPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CASH_BANK_LIST_VO_