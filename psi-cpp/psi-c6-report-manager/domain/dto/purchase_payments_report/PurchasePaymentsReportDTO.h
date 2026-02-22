#pragma once
#ifndef _PURCHASE_PAYMENTS_REPORT_DTO_
#define _PURCHASE_PAYMENTS_REPORT_DTO_
#include "../../GlobalInclude.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
收发数据DTO
*/
class Receipt_Dispatch : public oatpp::DTO
{
	// 初始化
	DTO_INIT(Receipt_Dispatch, DTO);

	// 成本
	DTO_FIELD(Float64, cost);
	DTO_FIELD_INFO(cost) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.balance.cost");
	}

	// 数量
	DTO_FIELD(Int64, quantity);
	DTO_FIELD_INFO(quantity) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.balance.quantity");
	}

	// 总成本
	DTO_FIELD(Float64, tatal_cost);
	DTO_FIELD_INFO(tatal_cost) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.balance.tatal_cost");
	}
};

/*
商品收发明细表数据传输对象
*/
class PurchasePaymentsReportDTO : public oatpp::DTO
{
	DTO_INIT(PurchasePaymentsReportDTO, DTO);

	//编号ID
	DTO_FIELD(String, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.id");
	}
	//单据类型
	DTO_FIELD(String, bill_type);
	DTO_FIELD_INFO(bill_type) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.bill_type");
	}
	//所属组织
	DTO_FIELD(String, frame);
	DTO_FIELD_INFO(frame) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.frame");
	}
	//往来单位
	DTO_FIELD(String, associated_companies);
	DTO_FIELD_INFO(associated_companies) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.associated_companies");
	}
	//单据时间
	DTO_FIELD(String, time);
	DTO_FIELD_INFO(time) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.time");
	}
	//单据编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.number");
	}
	//商品名称
	DTO_FIELD(String, goods);
	DTO_FIELD_INFO(goods) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.goods");
	}
	//辅助属性
	DTO_FIELD(String, attr);
	DTO_FIELD_INFO(attr) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.attr");
	}
	//仓库
	DTO_FIELD(String, warehouse);
	DTO_FIELD_INFO(warehouse) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.warehouse");
	}
	//单位
	DTO_FIELD(String, unit);
	DTO_FIELD_INFO(unit) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.unit");
	}
	//入库
	DTO_FIELD(Object<Receipt_Dispatch>, stock_receipt);
	DTO_FIELD_INFO(stock_receipt) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.stock_receipt");
	}
	//出库
	DTO_FIELD(Object<Receipt_Dispatch>, stock_issue);
	DTO_FIELD_INFO(stock_issue) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.stock_issue");
	}
	//汇总
	DTO_FIELD(Object<Receipt_Dispatch>, summary);
	DTO_FIELD_INFO(summary) {
		info->description = ZH_WORDS_GETTER("purchase_payments_report.field.summary");
	}
};

/*
* 分页商品收发明细表传输对象
*/
class PurchasePaymentsReportPageDTO : public PageDTO<PurchasePaymentsReportDTO::Wrapper>
{
	DTO_INIT(PurchasePaymentsReportPageDTO, PageDTO<PurchasePaymentsReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_PURCHASE_PAYMENTS_REPORT_DTO_