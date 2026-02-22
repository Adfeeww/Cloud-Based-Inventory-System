#pragma once

#ifndef _PROCUREMENT_SUMMARY_LIST_QUERY_
#define _PROCUREMENT_SUMMARY_LIST_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include "ApiHelper.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class ProcurementSummaryListQuery : public PageQuery
{
    DTO_INIT(ProcurementSummaryListQuery, PageQuery);

    // 商品名称
    API_DTO_FIELD_DEFAULT(String, goods, ZH_WORDS_GETTER("procurementSummary.query.goods"));

    // 仓库信息
    API_DTO_FIELD_DEFAULT(String, warehouse, ZH_WORDS_GETTER("procurementSummary.query.warehouse"));

    // 供应商
    API_DTO_FIELD_DEFAULT(String, supplier, ZH_WORDS_GETTER("procurementSummary.query.supplier"));

    // 用户
    API_DTO_FIELD_DEFAULT(String, user, ZH_WORDS_GETTER("procurementSummary.query.user"));

    // 开始日期
    API_DTO_FIELD(String, startTime, ZH_WORDS_GETTER("procurementSummary.query.startTime"), false, "2024-01-01");

    // 结束日期
    API_DTO_FIELD(String, endTime, ZH_WORDS_GETTER("procurementSummary.query.endTime"),false, "2026-01-01");

    // 关联人员
    API_DTO_FIELD_DEFAULT(String, people, ZH_WORDS_GETTER("procurementSummary.query.people"));

    // 分组方式（按商品、供应商、用户、人员）
    API_DTO_FIELD(String, orderMethod, ZH_WORDS_GETTER("procurementSummary.query.orderMethod"), true, ZH_WORDS_GETTER("procurementSummary.query.orderMDefault"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_PROCUREMENT_SUMMARY_LIST_QUERY_