#pragma once

#ifndef _SALESRECEIPTSTABLEQUERY_
#define _SALESRECEIPTSTABLEQUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 销售收款表
 */
class SalesReceiptsTableQuery : public PageQuery
{
	DTO_INIT(SalesReceiptsTableQuery, PageQuery);
	// 客户、单据编号、单据开始日期、单据结束日期、核销状态、单据类型
	API_DTO_FIELD(String, customer, ZH_WORDS_GETTER("sales_receipts_table.field.customer"), false, "sy5");
	API_DTO_FIELD(String, number, ZH_WORDS_GETTER("sales_receipts_table.field.number"), false, "2510");
	API_DTO_FIELD(String, startTime, ZH_WORDS_GETTER("sales_receipts_table.field.startTime"), false, "2025-10-01");
	API_DTO_FIELD(String, endTime, ZH_WORDS_GETTER("sales_receipts_table.field.endTime"), false, "2025-11-30");
	API_DTO_FIELD(Int32, nucleus, ZH_WORDS_GETTER("sales_receipts_table.field.nucleus"), false, 2);
	API_DTO_FIELD(String, type, ZH_WORDS_GETTER("sales_receipts_table.field.type"), false, "sre");
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_SALESRECEIPTSTABLEQUERY_