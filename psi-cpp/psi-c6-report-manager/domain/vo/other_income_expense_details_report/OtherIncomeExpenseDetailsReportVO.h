#pragma once
#ifndef _OTHER_INCOME_EXPENSE_DETAILS_REPORT_VO_
#define _OTHER_INCOME_EXPENSE_DETAILS_REPORT_VO_

#include "../../GlobalInclude.h"
#include "../../dto/other_income_expense_details_report/OtherIncomeExpenseDetailsReportDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
其他收支明细表显示JsonVO，用于响应给客户端的Json对象
*/
class OtherIncomeExpenseDetailsReportVO : public JsonVO<OtherIncomeExpenseDetailsReportDTO::Wrapper>
{
	DTO_INIT(OtherIncomeExpenseDetailsReportVO, JsonVO<OtherIncomeExpenseDetailsReportDTO::Wrapper>);
};

/*
其他收支明细表分页显示JsonVO，用于响应给客户端的Json对象
*/
class OtherIncomeExpenseDetailsReportPageVO : public JsonVO<OtherIncomeExpenseDetailsReportPageDTO::Wrapper>
{
	DTO_INIT(OtherIncomeExpenseDetailsReportPageVO, JsonVO<OtherIncomeExpenseDetailsReportPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_OTHER_INCOME_EXPENSE_DETAILS_REPORT_VO_