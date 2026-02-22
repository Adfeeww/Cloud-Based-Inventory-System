#pragma once
#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DTO_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


/*
应收账款明细表新增数据传输对象（一个对象所具有的所有字段）
*/
class AccountsReceivableDetailReportDTO : public oatpp::DTO
{
	DTO_INIT(AccountsReceivableDetailReportDTO, DTO);

	/*
		DTO_FIELD_INFO(sex) {
		info->description = ZH_WORDS_GETTER("sample.field.sex");
	}
	*/
	
	//1客户
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.customer");
	}
	//2单据类型
	DTO_FIELD(String, type);
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type");
	}
	//3所属组织
	DTO_FIELD(String, frame);
	DTO_FIELD_INFO(frame) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.frame");
	}
	//4单据时间
	DTO_FIELD(String, time);
	DTO_FIELD_INFO(time) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.time");
	}
	//5单据编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.number");
	}
	//6增加应收款
	DTO_FIELD(Float64, addReceivable);
	DTO_FIELD_INFO(addReceivable) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.addReceivable");
	}
	//7增加预收款
	DTO_FIELD(Float64, addAdvance);
	DTO_FIELD_INFO(addAdvance) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.addAdvance");
	}
	//8应收款余额
	DTO_FIELD(Float64, arBalance);
	DTO_FIELD_INFO(arBalance) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.arBalance");
	}
	//9备注
	DTO_FIELD(String, data);
	DTO_FIELD_INFO(data) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.data");
	}
};

/*
* 应收账款明细表传输对象
*/
class AccountsReceivableDetailReportPageDTO : public PageDTO<AccountsReceivableDetailReportDTO::Wrapper>
{
	DTO_INIT(AccountsReceivableDetailReportPageDTO, PageDTO<AccountsReceivableDetailReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DTO_