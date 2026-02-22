#pragma once
#ifndef _SALES_ORDER_TRACKING_REPORT_SERVICE_
#define _SALES_ORDER_TRACKING_REPORT_SERVICE_
#include "domain/vo/sales_order_tracking_report/SalesOrderTrackingReportVO.h"
#include "domain/query/sales_order_tracking_report/SalesOrderTrackingReportQuery.h"
#include "domain/dto/sales_order_tracking_report/SalesOrderTrackingReportDTO.h"

/**
 * 销售订单跟踪表查询服务实现
 */
class SalesOrderTrackingReportService
{
public:
	// 分页查询所有数据
	SalesOrderTrackingReportPageDTO::Wrapper listAll(const SalesOrderTrackingReportQuery::Wrapper& query);
	
};

#endif // _SALES_ORDER_TRACKING_REPORT_SERVICE_