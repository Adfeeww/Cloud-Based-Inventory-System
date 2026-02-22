#pragma once

/*
@author: WEIÂ×
@date: 2025/10/26
*/

#ifndef _GOODS_SUMMARY_REPORT_DAO_H_
#define _GOODS_SUMMARY_REPORT_DAO_H_
#include "BaseDAO.h"
#include <string>
#include <memory>

#include "../../domain/dto/goods_summary_report/GoodsSummaryReportDTO.h"
#include "../../domain/do/goods_summary_report/GoodSummaryReportViewDO.h"
#include "../../domain/query/goods_summary_report/GoodsSummaryReportQuery.h"

class GoodsSummaryReportDAO : public BaseDAO
{
public:

	std::list<PtrGoodSummaryReportViewDO> selectWithPage(const GoodsSummaryReportQuery::Wrapper& query);

	
	uint64_t getCount(const GoodsSummaryReportQuery::Wrapper& query);

private:
	std::string queryConditionBuilder(const GoodsSummaryReportQuery::Wrapper& query, SqlParams& params);

	void buildBusinessJoin(const GoodsSummaryReportQuery::Wrapper& query, SqlParams& params, stringstream& sqlCondition, const string& table, const string& target);
	void buildSwapJoin(const GoodsSummaryReportQuery::Wrapper& query, SqlParams& params, stringstream& sqlCondition);
	void buildRoomStateJoin(const GoodsSummaryReportQuery::Wrapper& query, SqlParams& params, stringstream& sqlCondition);
};

#endif // !_GOODS_SUMMARY_REPORT_DAO_H_ 