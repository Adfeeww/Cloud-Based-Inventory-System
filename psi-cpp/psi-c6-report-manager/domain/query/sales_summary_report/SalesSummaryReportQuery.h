#pragma once
#ifndef _SalesSummaryReport_QUERY_
#define _SalesSummaryReport_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
销售汇总表分页查询
*/
class SalesSummaryReportQuery : public PageQuery  //基于分页查询衍生的根据不同字段的查询
{
	DTO_INIT(SalesSummaryReportQuery, PageQuery);

	//商品名称
	DTO_FIELD(String, goods);
	DTO_FIELD_INFO(goods) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.goods");
	}
	//仓库
	DTO_FIELD(String, warehouse);
	DTO_FIELD_INFO(warehouse) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.warehouse");
	}
	//客户 
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.customer");
	}
	//用户 
	DTO_FIELD(String, user);
	DTO_FIELD_INFO(user) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.user");
	}
	//起始日期 
	DTO_FIELD(String, start_date);
	DTO_FIELD_INFO(start_date) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.start_date");
	}
	//结束日期 
	DTO_FIELD(String, end_date);
	DTO_FIELD_INFO(end_date) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.end_date");
	}
	//关联人员
	DTO_FIELD(String, people);
	DTO_FIELD_INFO(people) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.people");
	}
	//按哪个（商品0，客户1，用户2，人员3）关键字查询
	DTO_FIELD(Int32, according);
	DTO_FIELD_INFO(according) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.according");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif //_SalesSummaryReport_QUERY_