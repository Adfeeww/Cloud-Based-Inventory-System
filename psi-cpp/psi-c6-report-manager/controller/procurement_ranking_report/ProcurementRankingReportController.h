#ifndef _PROCUREMENT_RANKING_REPORT_CONTROLLER_
#define _PROCUREMENT_RANKING_REPORT_CONTROLLER_
#include "domain/dto/procurement_ranking_report/ProcurementRankingReportDTO.h"
#include "domain/query/procurement_ranking_report/ProcurementRankingReportQuery.h"
#include "domain/vo/procurement_ranking_report/ProcurementRankingReportVO.h"
#include "ApiHelper.h"
#include OATPP_CODEGEN_BEGIN(ApiController)

class ProcurementRankingReportController : public oatpp::web::server::api::ApiController
{

	API_ACCESS_DECLARE(ProcurementRankingReportController);
	
public:
	//查询接口
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("procurement_ranking.query.summary"), queryProcurementRanking, ProcurementRankingQuery, ProcurementRankingPageJsonVO::Wrapper, ZH_WORDS_GETTER("procurement_ranking.tag1"));
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/procurementRanking/queryRanking", queryProcurementRanking, QUERIES(QueryParams, queryParams), API_HANDLER_QUERY_PARAM(userQuery, ProcurementRankingQuery, queryParams); API_HANDLER_RESP_VO(execQueryProcurementRanking(userQuery)););

	//导出接口 
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("procurement_ranking.export.summary"), exportProcurementRanking, ProcurementRankingQuery, Void, ZH_WORDS_GETTER("procurement_ranking.tag1"));
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/procurementRanking/exportRanking", exportProcurementRanking, QUERIES(QueryParams, queryParams), API_HANDLER_QUERY_PARAM(userQuery, ProcurementRankingQuery, queryParams); return execExportProcurementRanking(userQuery););

private:
	ProcurementRankingPageJsonVO::Wrapper execQueryProcurementRanking(const ProcurementRankingQuery::Wrapper& query);
	std::shared_ptr<OutgoingResponse> execExportProcurementRanking(const ProcurementRankingQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController)
#endif