#pragma once
#ifndef _SALESINCOMESTATEMENT_DTO_
#define _SALESINCOMESTATAMENT_DTO_
#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class SalesIncomeStatementDTO : public oatpp::DTO//销售利润表传输对象
{
	DTO_INIT(SalesIncomeStatementDTO, DTO);
	//编号
	DTO_FIELD(String, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.id");
	}
	//单据类型
	DTO_FIELD(String, bill_type);
	DTO_FIELD_INFO(bill_type) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_type");
	}
	//所属组织
	DTO_FIELD(String, belonging_organization);
	DTO_FIELD_INFO(belonging_organization) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.belonging_organization");
	}
	//客户
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.customer");
	}
	//单据时间
	DTO_FIELD(String, bill_time);
	DTO_FIELD_INFO(bill_time) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field. bill_time");
	}
	//单据编号
	DTO_FIELD(String, bill_number);
	DTO_FIELD_INFO(bill_number) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_number");
	}
	//单据金额
	DTO_FIELD(Float64, bill_amount);
	DTO_FIELD_INFO(bill_amount) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_amount");
	}
	//优惠金额
	DTO_FIELD(Float64, discount_amount);
	DTO_FIELD_INFO(discount_amount) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.discount_amount");
	}
	//实际金额
	DTO_FIELD(Float64, actual_amount);
	DTO_FIELD_INFO(actual_amount) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.actual_amount");
	}
	//成本
	DTO_FIELD(Float64, cost);
	DTO_FIELD_INFO(cost) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.cost");
	}
	//毛利润
	DTO_FIELD(Float64, gross_profit);
	DTO_FIELD_INFO(gross_profit) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.gross_profit");
	}
	//毛利率
	DTO_FIELD(Float64, gross_profit_margin);
	DTO_FIELD_INFO(gross_profit_margin) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.gross_profit_margin");
	}
	//单据费用
	DTO_FIELD(Float64, bill_fee);
	DTO_FIELD_INFO(bill_fee) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_fee");
	}
	//净利润
	DTO_FIELD(Float64, net_profit);
	DTO_FIELD_INFO(net_profit) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.net_profit");
	}
	//净利率
	DTO_FIELD(Float64, net_profit_margin);
	DTO_FIELD_INFO(net_profit_margin) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.net_profit_margin");
	}
	//核销金额
	DTO_FIELD(Float64, write_off_amount);
	DTO_FIELD_INFO(write_off_amount) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.write_off_amount");
	}
	//核销状态
	DTO_FIELD(String, write_off_status);
	DTO_FIELD_INFO(write_off_status) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.write_off_status");
	}
	//制单人
	DTO_FIELD(String, bill_preparer);
	DTO_FIELD_INFO(bill_preparer) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.bill_preparer");
	}
	//关联人员
	DTO_FIELD(String, relevant_personnel);
	DTO_FIELD_INFO(relevant_personnel) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.relevant_personnel");
	}
	//备注信息
	DTO_FIELD(String, remark_information);
	DTO_FIELD_INFO(remark_information) {
		info->description = ZH_WORDS_GETTER("sales_income_statement.field.remark_information");
	}
};
class SalesIncomeStatementPageDTO : public PageDTO<SalesIncomeStatementDTO::Wrapper>//分页销售利润表传输对象
{
	DTO_INIT(SalesIncomeStatementPageDTO, PageDTO<SalesIncomeStatementDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
#endif
