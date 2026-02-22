#pragma
#ifndef _SALES_RANKING_TABLE_CONTROLLER_H
#define _SALES_RANKING_TABLE_CONTROLLER_H

#include"ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sales_ranking_report/SalesRankingReportQuery.h"
#include "domain/dto/sales_ranking_report/SalesRankingReportDTO.h"
#include "domain/vo/sales_ranking_report/SalesRankingReportVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class SalesRankingReport :public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(SalesRankingReport);

public:
	//查询报表中销售排行
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("sales_ranking_report.summary"), getSalesRankingTable, SalesRankingTableQuery, SalesRankingReportJsonVO::Wrapper, ZH_WORDS_GETTER("sales_ranking_report.tag.t1"));
	ENDPOINT(API_M_GET, "report/sor-ranking", getSalesRankingTable,QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		API_HANDLER_QUERY_PARAM(query, SalesRankingTableQuery, queryParams);

		API_HANDLER_RESP_VO(execSalesRankingTableQuery(query));
	};

	//报表销售排行导出接口
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("sales_ranking_report.export.summary"), exportSalesRankingTable, SalesRankingTableQuery, Void, ZH_WORDS_GETTER("sales_ranking_report.tag.t1"));
	ENDPOINT(API_M_GET, "report/sor-ranking/export", exportSalesRankingTable, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		API_HANDLER_QUERY_PARAM(query, SalesRankingTableQuery, queryParams);
		return execExportSalesRankingTableQuery(query);
	};

private:
	//执行报表中销售排行查询
	SalesRankingReportJsonVO::Wrapper execSalesRankingTableQuery(const SalesRankingTableQuery::Wrapper&query);
	std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> execExportSalesRankingTableQuery(const SalesRankingTableQuery::Wrapper& query);
};
#undef API_TAG_2 
#undef API_TAG_1 
#include OATPP_CODEGEN_END(ApiController)
#endif // !_SALES_RANKING_TABLE_CONTROLLER_H
