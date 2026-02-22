#pragma once

#ifndef _SalesSummaryReport_DTO_
#define _SalesSummaryReport_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


/**
 * 销售汇总表传输模型
 */
class SalesSummaryReportDTO : public oatpp::DTO
{
	DTO_INIT(SalesSummaryReportDTO, DTO);

	/*不向用户展示*/
	//编号
	/*DTO_FIELD(String, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.id");
	}*/

	/*用户可见*/
	//商品名称
	DTO_FIELD(String, goods);
	DTO_FIELD_INFO(goods) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.goods");
	}
	//辅助属性
	DTO_FIELD(String, attr);
	DTO_FIELD_INFO(attr) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.attr");
	}
	//仓库
	DTO_FIELD(String, warehouse);
	DTO_FIELD_INFO(warehouse) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.warehouse");
	}
	//单位
	DTO_FIELD(String, unit);
	DTO_FIELD_INFO(unit) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.unit");
	}
	//销售单单价
	DTO_FIELD(Float64, sale_price);
	DTO_FIELD_INFO(sale_price) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.sale.sale_price");
	}
	//销售单数量
	DTO_FIELD(Int64, sale_amount);
	DTO_FIELD_INFO(sale_amount) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.sale.sale_amount");
	}
	//销售单金额
	DTO_FIELD(Float64, sale_sum);
	DTO_FIELD_INFO(sale_sum) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.sale.sale_sum");
	}
	//销售单退货单单价
	DTO_FIELD(Float64, return_price);
	DTO_FIELD_INFO(return_price) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.return.return_price");
	}
	//销售退货单数量
	DTO_FIELD(Int64, return_amount);
	DTO_FIELD_INFO(return_amount) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.return.return_amount");
	}
	//销售退货单金额
	DTO_FIELD(Float64, return_sum);
	DTO_FIELD_INFO(return_sum) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.return.return_sum");
	}
	//汇总数量
	DTO_FIELD(Int64, summary_amount);
	DTO_FIELD_INFO(summary_amount) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.summary.summary_amount");
	}
	//汇总金额
	DTO_FIELD(Float64, summary_sum);
	DTO_FIELD_INFO(summary_sum) {
		info->description = ZH_WORDS_GETTER("sales_summary_report.field.summary.summary_sum");
	}
};

/**
 * 销售汇总表分页传输对象
 */
class SalesSummaryReportPageDTO : public PageDTO<SalesSummaryReportDTO::Wrapper>
{
	DTO_INIT(SalesSummaryReportPageDTO, PageDTO<SalesSummaryReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_SalesSummaryReport_DTO_