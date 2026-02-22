#pragma once
#ifndef _INCOMESTATEMENT_VO_
#define _INCOMESTATEMENT_VO_
#include "../../GlobalInclude.h"
#include "../../dto/income_statement/IncomeStatementDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class IncomeStatementVO : public JsonVO<IncomeStatementDTO::Wrapper>//利润表jsonvo，用于响应给客户端的Json对象
{
	DTO_INIT(IncomeStatementVO, JsonVO<IncomeStatementDTO::Wrapper>);
};
class IncomeStatementPageVO : public JsonVO<IncomeStatementPageDTO::Wrapper>//利润表分页jsonvo，用于响应给客户端的Json对象
{
	DTO_INIT(IncomeStatementPageVO, JsonVO<IncomeStatementPageDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
#endif