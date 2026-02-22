#pragma once

/*
@author: WEI伦
@date: 2025/10/26
*/

#ifndef _SALES_RANKING_TABLE_DAO_H_
#define _SALES_RANKING_TABLE_DAO_H_
#include "BaseDAO.h"
#include <string>
#include <memory>

#include "../../domain/dto/sales_ranking_report/SalesRankingReportDTO.h"
#include "../../domain/do/sales_ranking_report/SalesRankingReportViewDO.h"
#include "../../domain/query/sales_ranking_report/SalesRankingReportQuery.h"


class SalesRankingReportDAO : public BaseDAO
{
public:

	std::list<PtrSalesRankingReportViewDO> selectWithPage(const SalesRankingTableQuery::Wrapper& query);

	// 获取总记录数（用于分页计算）
	uint64_t getCount(const SalesRankingTableQuery::Wrapper& query);

private:
	std::string queryConditionBuilder(const SalesRankingTableQuery::Wrapper& query, SqlParams& params);
};

#endif // !_SALES_RANKING_TABLE_DAO_H_ 