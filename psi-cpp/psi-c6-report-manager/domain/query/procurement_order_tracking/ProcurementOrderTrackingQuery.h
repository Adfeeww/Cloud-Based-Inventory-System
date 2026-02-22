#ifndef _PROCUREMENT_ORDER_TRACKING_QUERY_
#define _PROCUREMENT_ORDER_TRACKING_QUERY_
#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include "ApiHelper.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class ProcurementOrderTrackingQuery : public PageQuery
{
    DTO_INIT(ProcurementOrderTrackingQuery, PageQuery);

    // 供应商
    API_DTO_FIELD(String, supplier, ZH_WORDS_GETTER("procurement_tracking.query.supplier"), false, "");
    // 商品名称
    API_DTO_FIELD(String, goods, ZH_WORDS_GETTER("procurement_tracking.query.goods"), false, "");

    // 订单编号
    API_DTO_FIELD(String, number, ZH_WORDS_GETTER("procurement_tracking.query.number"), false, "");

    // 入库状态数组
    //API_DTO_FIELD(List<Int32>, state, ZH_WORDS_GETTER("procurement_tracking.query.state"), false, nullptr);
    API_DTO_FIELD(String, state, ZH_WORDS_GETTER("procurement_tracking.query.state"), false, nullptr);


    // 单据开始日期
    API_DTO_FIELD(String, startTime, ZH_WORDS_GETTER("procurement_tracking.query.startTime"), false, "2024-10-21");

    // 单据结束日期
    API_DTO_FIELD(String, endTime, ZH_WORDS_GETTER("procurement_tracking.query.endTime"), false, "2025-10-21");

    // 到货开始时间
    API_DTO_FIELD(String, startArrival, ZH_WORDS_GETTER("procurement_tracking.query.startArrival"), false, "");

    // 到货结束时间
    API_DTO_FIELD(String, endArrival, ZH_WORDS_GETTER("procurement_tracking.query.endArrival"), false, "");

    // 仓库信息数组
    //API_DTO_FIELD(Vector<String>, warehouse, ZH_WORDS_GETTER("procurement_tracking.query.warehouse"), false, nullptr);
    API_DTO_FIELD(String, warehouse, ZH_WORDS_GETTER("procurement_tracking.query.warehouse"), false, nullptr);

    // 排序方式（0:单据排序，1:商品排序）
    API_DTO_FIELD(Int32, type, ZH_WORDS_GETTER("procurement_tracking.query.type"), false, 0);
};

#include OATPP_CODEGEN_END(DTO)
#endif