#pragma once
#ifndef _CONTACT_UNIT_ARREARS_REPORT_QUERY_
#define _CONTACT_UNIT_ARREARS_REPORT_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
往来单位欠款表导出对象（导出所需的字段暂时定为查询所需字段）
*/
class ContactUnitArrearsReportQuery : public PageQuery
{
	DTO_INIT(ContactUnitArrearsReportQuery, PageQuery);

	//1单位名称
	DTO_FIELD(String, name);
	DTO_FIELD_INFO(name) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.name");
	}
	//2单位编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.number");
	}
	//3单位类型（0:客户|1:供应商）默认2或其它值都查询，选择序号int
	DTO_FIELD(Int32, contactType);
	DTO_FIELD_INFO(contactType) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType");
	}
	//4备注信息
	DTO_FIELD(String, data);
	DTO_FIELD_INFO(data) {
		info->description = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.data");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif //_CONTACT_UNIT_ARREARS_REPORT_QUERY_