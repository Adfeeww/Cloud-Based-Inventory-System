#pragma once
#ifndef _PURCHASE_PAYMENTS_REPORT_QUERY_
#define	_PURCHASE_PAYMENTS_REPORT_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include "ApiHelper.h"
#include "oatpp/core/Types.hpp"
#include "oatpp/core/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class PurchasePaymentsReportQuery : public PageQuery
{
	DTO_INIT(PurchasePaymentsReportQuery, PageQuery);
	//商品名称 goods
	DTO_FIELD(String, goods);
	DTO_FIELD_INFO(goods) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.goods");
	}
	//仓库信息 warehouse_information
	DTO_FIELD(String, warehouse_information);
	DTO_FIELD_INFO(warehouse_information) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.warehouse_information");
	}
	//起始日期 start_date
	DTO_FIELD(String, start_date);
	DTO_FIELD_INFO(start_date) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.start_date");
	}
	//结束日期 end_date
	DTO_FIELD(String, end_date);
	DTO_FIELD_INFO(end_date) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.end_date");
	}
	//单据类型 bill_type
	DTO_FIELD(String, bill_type);
	DTO_FIELD_INFO(bill_type) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.bill_type");
	}
public:

	// 声明sort_field成员（类型为oatpp::String，字段名sort_field）
	DTO_FIELD(oatpp::String, sort_field);

	// 同理声明sort_order等其他成员
	DTO_FIELD(oatpp::String, sort_order);
};


#include OATPP_CODEGEN_END(DTO)

#endif // !_PURCHASE_PAYMENTS_REPORT_QUERY_