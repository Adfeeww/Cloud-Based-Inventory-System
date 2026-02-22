#pragma once
#ifndef PROCUREMENT_DETAIL_REPORT_SERVICE_H
#define PROCUREMENT_DETAIL_REPORT_SERVICE_H

#include "domain/query/procurement_detail_report/ProcurementDetailReportQuery.h"
#include "domain/dto/procurement_detail_report/ProcurementDetailReportDTO.h"
#include "dao/procurement_detail_report/ProcurementDetailReportDAO.h"
#include "dao/procurement_detail_report/ProcurementDetailReportMapper.h"
#include "domain/do/procurement_detail_report/ProcurementDetailReportDO.h"
class ProcurementDetailReportService
{
public:
	// 返回分页 DTO（声明必须与 .cpp 定义完全一致）
	ProcurementDetailReportPageDTO::Wrapper listAll(const ProcurementDetailReportQuery::Wrapper& query);
};

#endif // PROCUREMENT_DETAIL_REPORT_SERVICE_H
