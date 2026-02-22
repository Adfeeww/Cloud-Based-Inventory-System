#pragma once
#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_VO
#define _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_VO

#include "../../GlobalInclude.h"
#include "../../dto/product_inventory_transactions_report/ProductInventoryTransactionsReportDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
采购付款表jsonvo，用于响应给客户端的Json对象
*/
class ProductInventoryTransactionsReportVO : public JsonVO<ProductInventoryTransactionsReportDTO::Wrapper>
{
	DTO_INIT(ProductInventoryTransactionsReportVO, JsonVO<ProductInventoryTransactionsReportDTO::Wrapper>);
};
/*
采购付款表分页显示JsonVO，用于响应给客户端的Json对象
*/
class ProductInventoryTransactionsReportPageVO : public JsonVO<ProductInventoryTransactionsReportPageDTO::Wrapper>
{
	DTO_INIT(ProductInventoryTransactionsReportPageVO, JsonVO<ProductInventoryTransactionsReportPageDTO::Wrapper>);
};


#include OATPP_CODEGEN_END(DTO)

#endif // !_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_VO