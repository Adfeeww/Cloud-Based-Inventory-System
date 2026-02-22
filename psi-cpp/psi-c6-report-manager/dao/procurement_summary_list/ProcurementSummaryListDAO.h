#pragma once

#ifndef _PROCUREMENT_SUMMARY_LIST_DAO_
#define _PROCUREMENT_SUMMARY_LIST_DAO_
#include "BaseDAO.h"
#include "../../domain/do/procurement_summary_list/ProcurementSummaryListDO.h"
#include "../../domain/query/procurement_summary_list/ProcurementSummaryListQuery.h"

/**
 * 采购汇总表数据库操作实现
 */
class ProcurementSummaryListDAO : public BaseDAO
{
private:
	inline std::string queryConditionBuilder(const ProcurementSummaryListQuery::Wrapper& query, SqlParams& params);
public:
	// 统计数据条数
	uint64_t count(const ProcurementSummaryListQuery::Wrapper& query);
	// 分页查询数据
	std::list<ProcurementSummaryListViewDO> selectWithPage(const ProcurementSummaryListQuery::Wrapper& query);
};
#endif // !_PROCUREMENT_SUMMARY_LIST_DAO_