#pragma once
#ifndef _CONTACT_UNIT_ARREARS_REPORT_SERVICE_
#define _CONTACT_UNIT_ARREARS_REPORT_SERVICE_
#include "domain/vo/contact_unit_arrears_report/ContactUnitArrearsReportVO.h"
#include "domain/query/contact_unit_arrears_report/ContactUnitArrearsReportQuery.h"
#include "domain/dto/contact_unit_arrears_report/ContactUnitArrearsReportDTO.h"

/**
 * 往来单位欠款表查询服务实现
 */
class ContactUnitArrearsReportService
{
public:
	// 分页查询所有数据
	ContactUnitArrearsReportPageDTO::Wrapper listAll(const ContactUnitArrearsReportQuery::Wrapper& query);

};

#endif // _CONTACT_UNIT_ARREARS_REPORT_SERVICE_