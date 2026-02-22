#pragma once
#ifndef _OTHER_INCOME_EXPENSE_DETAILS_REPORT_SERVICE_
#define _OTHER_INCOME_EXPENSE_DETAILS_REPORT_SERVICE_
#include "domain/vo/other_income_expense_details_report/OtherIncomeExpenseDetailsReportVO.h"
#include "domain/query/other_income_expense_details_report/OtherIncomeExpenseDetailsReportQuery.h"
#include "domain/dto/other_income_expense_details_report/OtherIncomeExpenseDetailsReportDTO.h"

/**
 * 其他收支明细表查询服务实现
 */
class OtherIncomeExpenseDetailsReportService
{
public:
	// 分页查询所有数据
	OtherIncomeExpenseDetailsReportPageDTO::Wrapper listAll(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query);

};

#endif // _OTHER_INCOME_EXPENSE_DETAILS_REPORT_SERVICE_