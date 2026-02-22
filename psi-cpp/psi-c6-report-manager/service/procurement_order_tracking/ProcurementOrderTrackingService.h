#pragma once

#ifndef _PROCUREMENT_ORDER_TRACKING_SERVICE_
#define _PROCUREMENT_ORDER_TRACKING_SERVICE_

#include "domain/dto/procurement_order_tracking/ProcurementOrderTrackingDTO.h"
#include "domain/query/procurement_order_tracking/ProcurementOrderTrackingQuery.h"
#include "domain/do/procurement_order_tracking/ProcurementOrderTrackingDO.h"
#include "dao/procurement_order_tracking/ProcurementOrderTrackingDAO.h"

/**
 * 采购订单跟踪表服务实现
 */
class ProcurementOrderTrackingService
{
public:
    // 分页查询采购订单跟踪数据
    ProcurementOrderTrackingPageDTO::Wrapper listAll(const ProcurementOrderTrackingQuery::Wrapper& query);

private:
    // DO对象转换为DTO对象
    void convertDOToDTO(ProcurementOrderTrackingDTO::Wrapper& dto, const PtrProcurementOrderTrackingViewDO& DO);

    // 验证查询参数
    bool validateQueryParams(const ProcurementOrderTrackingQuery::Wrapper& query);
};

#endif // _PROCUREMENT_ORDER_TRACKING_SERVICE_