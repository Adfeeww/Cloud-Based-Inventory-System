#pragma once

#ifndef _PROCUREMENT_SUMMARY_LIST_CONTROLLER_
#define _PROCUREMENT_SUMMARY_LIST_CONTROLLER_

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/procurement_summary_list/ProcurementSummaryListQuery.h"
#include "domain/dto/procurement_summary_list/ProcurementSummaryListDTO.h"
#include "domain/vo/procurement_summary_list/ProcurementSummaryListVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class ProcurementSummaryListController : public oatpp::web::server::api::ApiController {
    API_ACCESS_DECLARE(ProcurementSummaryListController);
public:
    // 定义查询接口描述
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("procurementSummary.query.summary"), queryProcurementSummaryList, ProcurementSummaryListQuery, ProcurementSummaryListPageJsonVO::Wrapper, ZH_WORDS_GETTER("procurementSummary.tag"));
    // 定义查询接口处理
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/procurementSummary/query", queryProcurementSummaryList, QUERIES(QueryParams, queryParams),
        API_HANDLER_QUERY_PARAM(userQuery, ProcurementSummaryListQuery, queryParams); API_HANDLER_RESP_VO(execQueryProcurementSummaryList(userQuery)););

    // 定义导出接口描述
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("procurementSummary.export.summary"), exportPurchaseSummary, ProcurementSummaryListQuery, ProcurementSummaryListPageJsonVO::Wrapper, ZH_WORDS_GETTER("procurementSummary.tag"));
    // 定义导出接口处理
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/procurementSummary/export", exportPurchaseSummary, QUERIES(QueryParams, queryParams),
        API_HANDLER_QUERY_PARAM(userQuery, ProcurementSummaryListQuery, queryParams); return execExportProcurementSummaryList(userQuery););

private:
    // 执行查询逻辑
    ProcurementSummaryListPageJsonVO::Wrapper execQueryProcurementSummaryList(const ProcurementSummaryListQuery::Wrapper& query);
    // 执行导出逻辑
    std::shared_ptr<OutgoingResponse> execExportProcurementSummaryList(const ProcurementSummaryListQuery::Wrapper& query);
};
#undef API_TAG_1
#undef API_TAG_2
#include OATPP_CODEGEN_END(ApiController)

#endif // !_PROCUREMENT_SUMMARY_LIST_CONTROLLER_
