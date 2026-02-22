#pragma once

#ifndef _PROCUREMENT_ORDER_TRACKING_CONTROLLER_
#define _PROCUREMENT_ORDER_TRACKING_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/procurement_order_tracking/ProcurementOrderTrackingQuery.h"
#include "domain/dto/procurement_order_tracking/ProcurementOrderTrackingDTO.h"
#include "domain/vo/procurement_order_tracking/ProcurementOrderTrackingVO.h"

// 0 取消API生成使用函数
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("procurement_tracking.tags.t1")

/**
 * 采购订单跟踪表控制器
 */
class ProcurementOrderTrackingController : public oatpp::web::server::api::ApiController // 1 继承控制器
{
    // 2 定义访问控制
    API_ACCESS_DECLARE(ProcurementOrderTrackingController);

    // 3 定义接口
public:
    // 3.1 分页查询接口定义
    ENDPOINT_INFO(queryProcurementOrderTracking) {
        // 定义接口标题
        API_DEF_ADD_TITLE(ZH_WORDS_GETTER("procurement_tracking.query.summary"));
        // 定义默认权限设置，可选填入，不填入ENDPOINT需要要添加API_HANDLER_AUTH_PARAME
        API_DEF_ADD_AUTH();
        // 定义响应封装格式
        API_DEF_ADD_RSP_JSON_WRAPPER(ProcurementOrderTrackingPageJsonVO);
        // 定义标签
        API_DEF_ADD_TAG(ZH_WORDS_GETTER("procurement_tracking.tag1"));
        // 定义分页查询参数
        API_DEF_ADD_PAGE_PARAMS();
        // 定义查询条件参数
        API_DEF_ADD_QUERY_PARAMS(String, "supplier", ZH_WORDS_GETTER("procurement_tracking.query.supplier"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "goods", ZH_WORDS_GETTER("procurement_tracking.query.goods"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "number", ZH_WORDS_GETTER("procurement_tracking.query.number"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "state", ZH_WORDS_GETTER("procurement_tracking.query.state"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "startTime", ZH_WORDS_GETTER("procurement_tracking.query.startTime"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "endTime", ZH_WORDS_GETTER("procurement_tracking.query.endTime"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "startArrival", ZH_WORDS_GETTER("procurement_tracking.query.startArrival"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "endArrival", ZH_WORDS_GETTER("procurement_tracking.query.endArrival"), "", false);
        API_DEF_ADD_QUERY_PARAMS(String, "warehouse", ZH_WORDS_GETTER("procurement_tracking.query.warehouse"), "", false);
        API_DEF_ADD_QUERY_PARAMS(Int32, "type", ZH_WORDS_GETTER("procurement_tracking.query.type"), 0, false);
    }
    // 3.2 分页查询接口处理
    ENDPOINT(API_M_GET, "/procurementOrderTracking/queryOrderTracking", queryProcurementOrderTracking, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
        // 转换查询参数为Query对象模板
        API_HANDLER_QUERY_PARAM(userQuery, ProcurementOrderTrackingQuery, queryParams);
        // 调用执行方法并响应
        API_HANDLER_RESP_VO(execQueryProcurementOrderTracking(userQuery));
    }

    // 3.1 导出接口定义
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("procurement_tracking.export.summary"), exportProcurementOrderTracking, ProcurementOrderTrackingQuery, Void, ZH_WORDS_GETTER("procurement_tracking.tag1"));
    // 3.2 导出接口处理
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/procurementOrderTracking/exportOrderTracking", exportProcurementOrderTracking, QUERIES(QueryParams, queryParams),
        API_HANDLER_QUERY_PARAM(userQuery, ProcurementOrderTrackingQuery, queryParams); return execExportProcurementOrderTracking(userQuery););

private:
    // 3.3 分页查询实现
    ProcurementOrderTrackingPageJsonVO::Wrapper execQueryProcurementOrderTracking(const ProcurementOrderTrackingQuery::Wrapper& query);
    // 3.3 导出实现
    std::shared_ptr<OutgoingResponse> execExportProcurementOrderTracking(const ProcurementOrderTrackingQuery::Wrapper& query);
};

#undef API_TAG

// 0 取消API生成使用函数
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // _PROCUREMENT_ORDER_TRACKING_CONTROLLER_