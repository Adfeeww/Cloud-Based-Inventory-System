#include "stdafx.h"
#include "ProcurementOrderTrackingService.h"

ProcurementOrderTrackingPageDTO::Wrapper ProcurementOrderTrackingService::listAll(const ProcurementOrderTrackingQuery::Wrapper& query)
{
    // 构建分页对象
    auto pages = ProcurementOrderTrackingPageDTO::createShared();
    pages->pageIndex = query->pageIndex;
    pages->pageSize = query->pageSize;

    //// 参数验证
    //if (!validateQueryParams(query)) {
    //    return pages;
    //}

    // 查询记录总数
    ProcurementOrderTrackingDAO dao;
    uint64_t count = dao.count(query);
    if (count <= 0) {
        return pages;
    }

    // 设置分页信息
    pages->total = count;
    pages->calcPages();

    // 查询分页数据
    list<PtrProcurementOrderTrackingViewDO> result = dao.selectWithPage(query, static_cast<uint32_t>(query->pageIndex), static_cast<uint32_t>(query->pageSize));
    // DO对象转换为DTO对象
    for (PtrProcurementOrderTrackingViewDO& item : result) {
        auto dto = ProcurementOrderTrackingDTO::createShared();
        convertDOToDTO(dto, item);
        pages->addData(dto);
    }

    return pages;
}


// 私有方法实现

void ProcurementOrderTrackingService::convertDOToDTO(ProcurementOrderTrackingDTO::Wrapper& dto, const PtrProcurementOrderTrackingViewDO& DO)
{
    // 基础订单信息
    dto->frame = DO->getFrame();
    dto->supplier = DO->getSupplierName();
    dto->time = DO->getTime();
    dto->number = DO->getNumber();
    dto->arrival = DO->getArrival();
    dto->data = DO->getData();

    // 商品信息
    dto->goodsName = DO->getGoodsName();
    dto->attr = DO->getAttr();
    dto->warehouse = DO->getWarehouseName();
    dto->unit = DO->getUnit();

    // 金额信息
    dto->price = DO->getPrice();
    dto->nums = DO->getNums();
    dto->total = DO->getInfoTotal();
    dto->nns = DO->getUnreceivedNums(); // 未入库数量
    dto->nmy = DO->getUnreceivedAmount(); // 未入库金额

    // 状态信息 - 转换英文状态为中文显示
    auto status = DO->getCompletionStatus();
    if (status == "completed") {
        dto->state = "completed";
    } else if (status == "partial") {
        dto->state = "partial";
    } else if (status == "pending") {
        dto->state = "pending";
    } else {
        dto->state = status; // 如果是其他值，保持原样
    }
}

bool ProcurementOrderTrackingService::validateQueryParams(const ProcurementOrderTrackingQuery::Wrapper& query)
{
    // 验证分页参数
    if (query->pageIndex <= 0 || query->pageSize <= 0 || query->pageSize > 1000) {
        return false;
    }

    // 验证日期格式（简单验证）
    if (query->startTime && query->startTime.getValue("").length() != 10) {
        return false;
    }

    if (query->endTime && query->endTime.getValue("").length() != 10) {
        return false;
    }

    return true;
}