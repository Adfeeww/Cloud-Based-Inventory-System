#pragma once

#ifndef _PROCUREMENT_SUMMARY_LIST_DTO_
#define _PROCUREMENT_SUMMARY_LIST_DTO_
#include "../../GlobalInclude.h"
#include "ApiHelper.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class ProcurementSummaryListDTO : public oatpp::DTO
{
	DTO_INIT(ProcurementSummaryListDTO, DTO);
	// 商品名称
	API_DTO_FIELD_DEFAULT(String, goods, ZH_WORDS_GETTER("procurementSummary.field.goods"));
	// 辅助属性
	API_DTO_FIELD_DEFAULT(String, attr, ZH_WORDS_GETTER("procurementSummary.field.attr"));
	// 仓库
	API_DTO_FIELD_DEFAULT(String, warehouse, ZH_WORDS_GETTER("procurementSummary.field.warehouse"));
	// 单位
	API_DTO_FIELD_DEFAULT(String, unit, ZH_WORDS_GETTER("procurementSummary.field.unit"));
	// 采购单 - 单价
	API_DTO_FIELD_DEFAULT(Int64, buyPrice, ZH_WORDS_GETTER("procurementSummary.field.buyPrice"));
	// 采购单 - 数量
	API_DTO_FIELD_DEFAULT(Int64, buyNums, ZH_WORDS_GETTER("procurementSummary.field.buyNums"));
	// 采购单 - 金额
	API_DTO_FIELD_DEFAULT(Int64, buyAmount, ZH_WORDS_GETTER("procurementSummary.field.buyAmount"));
	// 采购退货单 - 单价
	API_DTO_FIELD_DEFAULT(Int64, brePrice, ZH_WORDS_GETTER("procurementSummary.field.brePrice"));
	// 采购退货单 - 数量
	API_DTO_FIELD_DEFAULT(Int64, breNums, ZH_WORDS_GETTER("procurementSummary.field.breNums"));
	// 采购退货单 - 金额
	API_DTO_FIELD_DEFAULT(Int64, breAmount, ZH_WORDS_GETTER("procurementSummary.field.breAmount"));
	// 汇总 - 数量
	API_DTO_FIELD_DEFAULT(Int64, totalNums, ZH_WORDS_GETTER("procurementSummary.field.totalNums"));
	// 汇总 - 金额
	API_DTO_FIELD_DEFAULT(Int64, totalAmount, ZH_WORDS_GETTER("procurementSummary.field.totalAmount"));

	// 若查询条件中不含以下字段，前端不显示
	API_DTO_FIELD_DEFAULT(String, supplier, ZH_WORDS_GETTER("procurementSummary.field.supplier"));
	API_DTO_FIELD_DEFAULT(String, user, ZH_WORDS_GETTER("procurementSummary.field.user"));
	API_DTO_FIELD_DEFAULT(String, people, ZH_WORDS_GETTER("procurementSummary.field.people"));

	// 采购总金额
	API_DTO_FIELD_DEFAULT(Int64, buyTotalAmount, ZH_WORDS_GETTER("procurementSummary.field.buyTotalAmount"));
	// 采购退货总金额
	API_DTO_FIELD_DEFAULT(Int64, breTotalAmount, ZH_WORDS_GETTER("procurementSummary.field.breTotalAmount"));
	// 汇总金额
	API_DTO_FIELD_DEFAULT(Int64, summaryAmount, ZH_WORDS_GETTER("procurementSummary.field.summaryAmount"));

};

// 现金银行报表分页数据传输模型
class ProcurementSummaryListPageDTO : public PageDTO<ProcurementSummaryListDTO::Wrapper>
{
	DTO_INIT(ProcurementSummaryListPageDTO, PageDTO<ProcurementSummaryListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_PROCUREMENT_SUMMARY_LIST_DTO_