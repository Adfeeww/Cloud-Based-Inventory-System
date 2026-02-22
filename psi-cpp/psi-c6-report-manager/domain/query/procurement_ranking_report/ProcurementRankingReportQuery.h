#ifndef _PROCUREMENT_RANKING_REPORT_QUERY_
#define _PROCUREMENT_RANKING_REPORT_QUERY_
#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include "ApiHelper.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class ProcurementRankingQuery : public PageQuery
{
	DTO_INIT(ProcurementRankingQuery,PageQuery);
	
	//商品名
	API_DTO_FIELD(String,name, ZH_WORDS_GETTER("procurement_ranking.query.name"),false,"");

	//商品号
	API_DTO_FIELD(String, number, ZH_WORDS_GETTER("procurement_ranking.query.number"), false, "");
	
	//单据开始日期
	API_DTO_FIELD(String, startTime, ZH_WORDS_GETTER("procurement_ranking.query.startTime"), false, "1990-10-20");

	//单据结束日期
	API_DTO_FIELD(String, endTime, ZH_WORDS_GETTER("procurement_ranking.query.endTime"), false, "2050-10-20");

};

#include OATPP_CODEGEN_END(DTO)
#endif