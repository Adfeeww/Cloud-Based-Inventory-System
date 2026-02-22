#pragma once
#ifndef _SALESINCOMESTATEMENT_QUERY_
#define _SALESINCOMESTATEMENT_QUERY_
#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class SalesIncomeStatementQuery : public PageQuery//分页查询利润表
{
	DTO_INIT(SalesIncomeStatementQuery, PageQuery);
	//客户
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.customer");
	}
	//单据编号
	DTO_FIELD(String, bill_number);
	DTO_FIELD_INFO(bill_number) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_number");
	}
	//起始日期
	DTO_FIELD(String, start_date);
	DTO_FIELD_INFO(start_date) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.start_date");
	}
	//结束日期
	DTO_FIELD(String, end_date);
	DTO_FIELD_INFO(end_date) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.end_date");
	}
	//制单人
	DTO_FIELD(String, bill_preparer);
	DTO_FIELD_INFO(bill_preparer) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_preparer");
	}
	//关联人员
	DTO_FIELD(String, relevant_personnel);
	DTO_FIELD_INFO(relevant_personnel) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.relevant_personnel");
	}
	//单据类型
	DTO_FIELD(String, bill_type);
	DTO_FIELD_INFO(bill_type) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_type");
	}
	//显示或隐藏明细
	DTO_FIELD(String, show_or_hide_details);
	DTO_FIELD_INFO(show_or_hide_details) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.show_or_hide_details");
	}
};
#include OATPP_CODEGEN_END(DTO)
#endif