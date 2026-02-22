#pragma once
#ifndef _SALES_RANKING_TABLE_QUERY_H_
#define _SALES_RANKING_TABLE_QUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class SalesRankingTableQuery :public PageQuery
{
	DTO_INIT(SalesRankingTableQuery, PageQuery);

	//商品名称
	DTO_FIELD(String, name);
	DTO_FIELD_INFO(name) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.name");
	}

	//商品编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.number");
	}

	//起始时间(YYYY-MM-DD)
	DTO_FIELD(String, startTime);
	DTO_FIELD_INFO(startTime) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.startTime");
	}

	//截至时间
	DTO_FIELD(String, endTime);
	DTO_FIELD_INFO(endTime) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.endTime");
	}

};

#include OATPP_CODEGEN_END(DTO)
#endif // !SALES_RANKING_TABLE_H_
