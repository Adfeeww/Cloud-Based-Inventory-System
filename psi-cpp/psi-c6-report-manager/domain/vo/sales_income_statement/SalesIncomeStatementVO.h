#pragma once
#ifndef _SALESINCOMESTATEMENT_VO_
#define _SALESINCOMESTATEMENT_VO_
#include "../../GlobalInclude.h"
#include "../../dto/sales_income_statement/SalesIncomeStatementDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class SalesIncomeStatementVO : public JsonVO<SalesIncomeStatementDTO::Wrapper>//销售利润表jsonvo，用于响应给客户端的Json对象
{
	DTO_INIT(SalesIncomeStatementVO, JsonVO<SalesIncomeStatementDTO::Wrapper>);
};
class SalesIncomeStatementPageVO : public JsonVO<SalesIncomeStatementPageDTO::Wrapper>//销售利润表分页jsonvo，用于响应给客户端的Json对象
{
	DTO_INIT(SalesIncomeStatementPageVO, JsonVO<SalesIncomeStatementPageDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
#endif