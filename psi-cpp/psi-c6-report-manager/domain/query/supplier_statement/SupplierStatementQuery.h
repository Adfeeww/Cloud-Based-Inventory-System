#pragma once

#ifndef _SUPPLIERSTATEMENTQUERY_
#define _SUPPLIERSTATEMENTQUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 
 */
class SupplierStatementQuery : public PageQuery
{
	DTO_INIT(SupplierStatementQuery, PageQuery);
	// 供应商、明细状态、单据开始日期、单据结束日期
	API_DTO_FIELD(String, supplier, ZH_WORDS_GETTER("supplier_statement.request.supplier"), true, "sy11");
	API_DTO_FIELD(Boolean, type, ZH_WORDS_GETTER("supplier_statement.request.type"), true, "true");
	API_DTO_FIELD(String, startTime, ZH_WORDS_GETTER("supplier_statement.request.startTime"), false, "2025-10-01");
	API_DTO_FIELD(String, endTime, ZH_WORDS_GETTER("supplier_statement.request.endTime"), false, "2025-11-30");
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_SUPPLIERSTATEMENTQUERY_