#pragma once
#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_QUERY_
#define	_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include "ApiHelper.h"
#include "oatpp/core/Types.hpp"
#include "oatpp/core/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class ProductInventoryTransactionsReportQuery : public PageQuery
{
	DTO_INIT(ProductInventoryTransactionsReportQuery, PageQuery);
	// 供应商 seller
	DTO_FIELD(String, seller);
	DTO_FIELD_INFO(seller) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.seller");
	}
	//单据编号 number
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.number");
	}
	//起始日期 start_date
	DTO_FIELD(String, start_date);
	DTO_FIELD_INFO(start_date) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.start_date");
	}
	//结束日期 end_date
	DTO_FIELD(String, end_date);
	DTO_FIELD_INFO(end_date) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.end_date");
	}
	//核销状态 verification_status
	DTO_FIELD(String, verification_status);
	DTO_FIELD_INFO(verification_status) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.verification_status");
	}
	//单据类型 bill_type
	DTO_FIELD(String, bill_type);
	DTO_FIELD_INFO(bill_type) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.bill_type");
	}
};


#include OATPP_CODEGEN_END(DTO)

#endif // !_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_QUERY_