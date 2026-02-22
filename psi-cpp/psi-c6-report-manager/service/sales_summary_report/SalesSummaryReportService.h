#pragma once
#ifndef _SalesSummaryReport_SERVICE_H_
#define _SalesSummaryReport_SERVICE_H_

#include "domain/query/sales_summary_report/SalesSummaryReportQuery.h"
#include "domain/dto/sales_summary_report/SalesSummaryReportDTO.h"

#include "domain/do/sales_summary_report/SalesSummaryReportDO.h"
#include "dao/sales_summary_report/SalesSummaryReportDAO.h"
#include "dao/sales_summary_report/SalesSummaryReportMapper.h"

#include "domain/vo/sales_summary_report/SalesSummaryReportVO.h"

class SalesSummaryReportService
{
public:
	// 返回分页 DTO（声明必须与 .cpp 定义完全一致）
	SalesSummaryReportPageDTO::Wrapper listAll(const SalesSummaryReportQuery::Wrapper& query);
};

#endif // _SalesSummaryReport_SERVICE_H_
