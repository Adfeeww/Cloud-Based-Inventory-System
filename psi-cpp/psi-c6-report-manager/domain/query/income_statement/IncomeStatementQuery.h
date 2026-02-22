#pragma once
#ifndef _INCOMESTATEMENT_QUERY_
#define _INCOMESTATEMENT_QUERY_
#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class IncomeStatementQuery : public PageQuery//分页查询利润表
{
	DTO_INIT(IncomeStatementQuery, PageQuery);
	//起始日期
	DTO_FIELD(String, start_date);
	DTO_FIELD_INFO(start_date) {
		info->description = ZH_WORDS_GETTER("income_statement.field.start_date");
	}
	//结束日期
	DTO_FIELD(String, end_date);
	DTO_FIELD_INFO(end_date) {
		info->description = ZH_WORDS_GETTER("income_statement.field.end_date");
	}
};
#include OATPP_CODEGEN_END(DTO)
#endif