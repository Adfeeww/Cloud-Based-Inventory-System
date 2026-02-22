#pragma once
#ifndef _INCOMESTATEMENT_DTO_
#define _INCOMESTATAMENT_DTO_
#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class IncomeStatementDTO : public oatpp::DTO//利润表传输对象
{
	DTO_INIT(IncomeStatementDTO, DTO);
	//编号
	DTO_FIELD(String, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("income_statement.field.id");
	}
	//序号
	DTO_FIELD(String, serial_number);
	DTO_FIELD_INFO(serial_number) {
		info->description = ZH_WORDS_GETTER("income_statement.field.serial_number");
	}
	//项目
	DTO_FIELD(String, item);
	DTO_FIELD_INFO(item) {
		info->description = ZH_WORDS_GETTER("income_statement.field.item");
	}
	//金额
	DTO_FIELD(Float64, amount);
	DTO_FIELD_INFO(amount) {
		info->description = ZH_WORDS_GETTER("income_statement.field.amount");
	}
};
class IncomeStatementPageDTO : public PageDTO<IncomeStatementDTO::Wrapper>//分页利润表传输对象
{
	DTO_INIT(IncomeStatementPageDTO, PageDTO<IncomeStatementDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
#endif
