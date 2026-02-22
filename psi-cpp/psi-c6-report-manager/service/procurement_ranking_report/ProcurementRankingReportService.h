#ifndef _PROCUREMENT_RANKING_SERVICE_
#define _PROCUREMENT_RANKING_SERVICE_
#include "domain/do/procurement_ranking_report/ProcurementRankingReportDO.h"
#include "domain/dto/procurement_ranking_report/ProcurementRankingReportDTO.h"
#include "domain/query/procurement_ranking_report/ProcurementRankingReportQuery.h"
#include "dao/procurement_ranking_report/ProcurementRankingReportDAO.h"
class ProcurementRankingService
{
public:
	//分页查询所有数据
	ProcurementRankingPageDTO::Wrapper listAll(const ProcurementRankingQuery::Wrapper& query);
	
};

#endif