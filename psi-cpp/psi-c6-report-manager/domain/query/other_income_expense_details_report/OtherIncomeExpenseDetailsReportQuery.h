#pragma once
#ifndef _OTHER_INCOME_EXPENSE_DETAILS_REPORT_QUERY_
#define _OTHER_INCOME_EXPENSE_DETAILS_REPORT_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
其他收支明细表导出对象（导出所需的字段暂时定为查询所需字段）
*/
class OtherIncomeExpenseDetailsReportQuery : public PageQuery
{
	DTO_INIT(OtherIncomeExpenseDetailsReportQuery, PageQuery);

	//1单据类型 0其他收入单 1其他支出单
	DTO_FIELD(Int32, type);
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.type");
	}
	//2单据编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.number");
	}
	//3开始单据时间（ice.time、oce.time）
	DTO_FIELD(String, startTime);
	DTO_FIELD_INFO(startTime) {
		info->description = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.startTime");
	}
	//4结束单据时间（ice.time、oce.time）
	DTO_FIELD(String, endTime);
	DTO_FIELD_INFO(endTime) {
		info->description = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.endTime");
	}
	//5收支类别 有所有已有的收支类别供选择
	DTO_FIELD(String, iet);
	DTO_FIELD_INFO(iet) {
		info->description = ZH_WORDS_GETTER("other_income_expense_details_report.ioceinfo.iet");
	}
	//6资金账户-结算账户
	DTO_FIELD(String, account);
	DTO_FIELD_INFO(account) {
		info->description = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.account");
	}
	//7备注信息
	DTO_FIELD(String, data);
	DTO_FIELD_INFO(data) {
		info->description = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.data");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif //_OTHER_INCOME_EXPENSE_DETAILS_REPORT_QUERY_