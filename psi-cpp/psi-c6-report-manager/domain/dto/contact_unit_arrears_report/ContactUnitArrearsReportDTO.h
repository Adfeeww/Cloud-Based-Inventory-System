#pragma once
#ifndef _CONTACT_UNIT_ARREARS_REPORT_DTO_
#define _CONTACT_UNIT_ARREARS_REPORT_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


/*
往来单位欠款表新增数据传输对象（一个对象所具有的所有字段）
*/
class ContactUnitArrearsReportDTO : public oatpp::DTO
{
	DTO_INIT(ContactUnitArrearsReportDTO, DTO);

	/*
		DTO_FIELD_INFO(sex) {
		info->description = ZH_WORDS_GETTER("sample.field.sex");
	}
	*/
	//1单位类型
	DTO_FIELD(String, contactType);
	DTO_FIELD_INFO(contactType) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType");
	}
	//2单位名称
	DTO_FIELD(String, name);
	DTO_FIELD_INFO(name) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.name");
	}
	//3单位编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.number");
	}
	//4应收款余额
	DTO_FIELD(Float64, receivableBal);
	DTO_FIELD_INFO(receivableBal) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.receivableBal");
	}
	//5应付款余额
	DTO_FIELD(Float64, payableBal);
	DTO_FIELD_INFO(payableBal) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.payableBal");
	}
	//6备注信息
	DTO_FIELD(String, data);
	DTO_FIELD_INFO(data) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.data");
	}
};

/*
* 往来单位欠款表传输对象
*/
class ContactUnitArrearsReportPageDTO : public PageDTO<ContactUnitArrearsReportDTO::Wrapper>
{
	DTO_INIT(ContactUnitArrearsReportPageDTO, PageDTO<ContactUnitArrearsReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_CONTACT_UNIT_ARREARS_REPORT_DTO_