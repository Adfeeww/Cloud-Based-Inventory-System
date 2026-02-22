#pragma once
#ifndef _GOODS_RECEIPT_DISPATCH_DTO_
#define _GOODS_RECEIPT_DISPATCH_DTO_

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)


/**
 * 余额统计DTO
 */
class Balance : public oatpp::DTO
{
	// 初始化
	DTO_INIT(Balance, DTO);

	// 单位成本
	DTO_FIELD(Float64, uct);
	DTO_FIELD_INFO(uct) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.balance.uct");
	}

	// 数量
	DTO_FIELD(Int64, uns);
	DTO_FIELD_INFO(uns) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.balance.uns");
	}

	// 成本总额
	DTO_FIELD(Float64, bct);
	DTO_FIELD_INFO(bct) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.balance.bct");
	}
};

/**
 * 商品收发汇总表数据DTO
 */
class GoodsSummaryReportDTO : public oatpp::DTO
{
	// 初始化
	DTO_INIT(GoodsSummaryReportDTO, DTO);

	//商品编号
	DTO_FIELD(String, name);
	DTO_FIELD_INFO(name) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.name");
	}
	//商品编号
	DTO_FIELD(String, warehouse);
	DTO_FIELD_INFO(warehouse) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.warehouse");
	}

	//商品编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.number");
	}

	// 商品规格型号
	DTO_FIELD(String, spec);
	DTO_FIELD_INFO(spec) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.spec");
	}

	// 单位
	DTO_FIELD(String, unit);
	DTO_FIELD_INFO(unit) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.unit");
	}
	
	// 汇总
	DTO_FIELD(Object<Balance>, sum);
	DTO_FIELD_INFO(sum) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.sum");
	}


	// 期初
	DTO_FIELD(Object<Balance>, state);
	DTO_FIELD_INFO(state) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.state");
	}

	// 采购单
	DTO_FIELD(Object<Balance>, buy);
	DTO_FIELD_INFO(buy) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.buy");
	}

	// 采购退货单
	DTO_FIELD(Object<Balance>, bre);
	DTO_FIELD_INFO(bre) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.bre");
	}

	// 销售单
	DTO_FIELD(Object<Balance>, sell);
	DTO_FIELD_INFO(sell) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.sell");
	}

	// 销售退货单
	DTO_FIELD(Object<Balance>, sre);
	DTO_FIELD_INFO(sre) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.sre");
	}

	// 调拨单-出
	DTO_FIELD(Object<Balance>, swapOut);
	DTO_FIELD_INFO(swapOut) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.swapOut");
	}

	// 调拨单-入
	DTO_FIELD(Object<Balance>, swapEnter);
	DTO_FIELD_INFO(swapEnter) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.swapEnter");
	}

	// 其它入库
	DTO_FIELD(Object<Balance>, entry);
	DTO_FIELD_INFO(entry) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.entry");
	}

	// 其它出库
	DTO_FIELD(Object<Balance>, extry);
	DTO_FIELD_INFO(extry) {
		info->description = ZH_WORDS_GETTER("goods_summary_report.field.extry");
	}
};

// 分页DTO
class GoodsSummaryReportPageDTO : public PageDTO<GoodsSummaryReportDTO::Wrapper>
{
	DTO_INIT(GoodsSummaryReportPageDTO, PageDTO<GoodsSummaryReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // _GOODS_RECEIPT_DISPATCH_DTO_