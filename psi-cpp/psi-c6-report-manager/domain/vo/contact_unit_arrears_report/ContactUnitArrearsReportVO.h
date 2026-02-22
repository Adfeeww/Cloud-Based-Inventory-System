#pragma once
#ifndef _CONTACT_UNIT_ARREARS_REPORT_VO_
#define _CONTACT_UNIT_ARREARS_REPORT_VO_

#include "../../GlobalInclude.h"
#include "../../dto/contact_unit_arrears_report/ContactUnitArrearsReportDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
往来单位欠款表显示JsonVO，用于响应给客户端的Json对象
*/
class ContactUnitArrearsReportVO : public JsonVO<ContactUnitArrearsReportDTO::Wrapper>
{
	DTO_INIT(ContactUnitArrearsReportVO, JsonVO<ContactUnitArrearsReportDTO::Wrapper>);
};

/*
往来单位欠款表分页显示JsonVO，用于响应给客户端的Json对象
*/
class ContactUnitArrearsReportPageVO : public JsonVO<ContactUnitArrearsReportPageDTO::Wrapper>
{
	DTO_INIT(ContactUnitArrearsReportPageVO, JsonVO<ContactUnitArrearsReportPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_CONTACT_UNIT_ARREARS_REPORT_VO_