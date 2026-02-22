#pragma once
#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DTO_
#define _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DTO_
#include "../../GlobalInclude.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
采购付款表数据传输对象
*/
class ProductInventoryTransactionsReportDTO : public oatpp::DTO
{
	DTO_INIT(ProductInventoryTransactionsReportDTO, DTO);

	//编号ID
	DTO_FIELD(String, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.id");
	}
	//单据类型
	DTO_FIELD(String, bill_type);
	DTO_FIELD_INFO(bill_type) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.bill_type");
	}
	//所属组织
	DTO_FIELD(String, frame);
	DTO_FIELD_INFO(frame) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.frame");
	}
	//供应商
	DTO_FIELD(String, seller);
	DTO_FIELD_INFO(seller) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.seller");
	}
	//单据时间
	DTO_FIELD(String, time);
	DTO_FIELD_INFO(time) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.time");
	}
	//单据编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.number");
	}
	//单据金额
	DTO_FIELD(Float64, amount_documents);
	DTO_FIELD_INFO(amount_documents) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.amount_documents");
	}
	//实际金额
	DTO_FIELD(Float64, actual_amount);
	DTO_FIELD_INFO(actual_amount) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.actual_amount");
	}
	//单据付款
	DTO_FIELD(Float64, bill_document);
	DTO_FIELD_INFO(bill_document) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.bill_document");
	}
	//应付款余额
	DTO_FIELD(Float64, amount_payable);
	DTO_FIELD_INFO(amount_payable) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.amount_payable");
	}
	//付款率
	DTO_FIELD(Float64, rate_payment);
	DTO_FIELD_INFO(rate_payment) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.rate_payment");
	}
	//核销状态
	DTO_FIELD(String, verification_status);
	DTO_FIELD_INFO(verification_status) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.verification_status");
	}
	//备注信息
	DTO_FIELD(String, data);
	DTO_FIELD_INFO(data) {
		info->description = ZH_WORDS_GETTER("product_inventory_transactions_report.field.data");
	}
};

/*
* 分页销售明细表传输对象
*/
class ProductInventoryTransactionsReportPageDTO : public PageDTO<ProductInventoryTransactionsReportDTO::Wrapper>
{
	DTO_INIT(ProductInventoryTransactionsReportPageDTO, PageDTO<ProductInventoryTransactionsReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DTO_