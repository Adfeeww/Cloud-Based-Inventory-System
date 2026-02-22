#pragma once
#ifndef PROCUREMENT_DETAIL_REPORT_DAO_H
#define PROCUREMENT_DETAIL_REPORT_DAO_H

#include "BaseDAO.h"
#include "../../domain/do/procurement_detail_report/ProcurementDetailReportDO.h"
#include "../../domain/query/procurement_detail_report/ProcurementDetailReportQuery.h"

/**
 * 采购明细表数据库操作实现
 */
class ProcurementDetailReportDAO : public BaseDAO
{
private:
	//************************************
	// Method:      queryConditionBuilder
	// FullName:    ProcurementDetailReportDAO::queryConditionBuilder
	// Access:      private 
	// Returns:     std::string 返回条件SQL语句，即WHERE部分的语句
	// Parameter:   const ProcurementDetailReportQuery::Wrapper& query 查询数据对象
	// Parameter:   SqlParams& params 存放查询数据的参数对象
	// Description: 查询条件构建器，根据查询数据对象动态构建查询条件相关参数
	//************************************
	inline std::string queryConditionBuilder(const ProcurementDetailReportQuery::Wrapper& query, SqlParams& params);
public:
	uint64_t count(const ProcurementDetailReportQuery::Wrapper& query);
	//统计数据条数
	//uint64_t count(const ProcurementDetailReportQuery::Wrapper& query);
	// 分页查询数据
	std::list<ProcurementDetailReportViewDOPtr> selectWithPage(const ProcurementDetailReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize);
};

#endif // !PROCUREMENT_DETAIL_REPORT_DAO_H