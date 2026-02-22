#pragma once

#ifndef _SALES_ORDER_TRACKING_REPORT_DAO_
#define _SALES_ORDER_TRACKING_REPORT_DAO_
#include "BaseDAO.h"
#include "../../domain/do/sales_order_tracking_report/SalesOrderTrackingReportDO.h"
#include "../../domain/query/sales_order_tracking_report/SalesOrderTrackingReportQuery.h"

/**
 * 销售订单跟踪表数据库操作实现
 */
class SalesOrderTrackingReportDAO : public BaseDAO
{
private:
	//************************************
	// Method:      queryConditionBuilder
	// FullName:    SalesOrderTrackingReportDAO::queryConditionBuilder
	// Access:      private 
	// Returns:     std::string 返回条件SQL语句，即WHERE部分的语句
	// Parameter:   const SalesOrderTrackingReportQuery::Wrapper& query 查询数据对象
	// Parameter:   SqlParams& params 存放查询数据的参数对象
	// Description: 查询条件构建器，根据SalesOrderTrackingReportQuery对象动态构建查询条件相关参数
	//************************************
	inline std::string queryConditionBuilder(const SalesOrderTrackingReportQuery::Wrapper& query, SqlParams& params);
public:
	// 统计数据条数
	uint64_t count(const SalesOrderTrackingReportQuery::Wrapper& query);
	// 条件分页查询数据
	std::list<SalesOrderTrackingReportViewDO> selectWithPage(const SalesOrderTrackingReportQuery::Wrapper& query);

};
#endif // _SALES_ORDER_TRACKING_REPORT_DAO_
