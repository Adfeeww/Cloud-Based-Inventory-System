#pragma once

#ifndef PROCUREMENT_ORDER_TRACKING_MAPPER_H
#define PROCUREMENT_ORDER_TRACKING_MAPPER_H

#include "Mapper.h"
#include "../../domain/do/procurement_order_tracking/ProcurementOrderTrackingDO.h"

/**
 * 采购订单跟踪表结果集映射器
 * 用于将SQL查询结果映射为ProcurementOrderTrackingViewDO对象
 */
class ProcurementOrderTrackingMapper : public Mapper<PtrProcurementOrderTrackingViewDO>
{
public:
    PtrProcurementOrderTrackingViewDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<ProcurementOrderTrackingViewDO>();

        // ==================== 基础订单信息 (来自 bor 表) ====================
        data->setId(resultSet->getString("id"));
        data->setFrame(resultSet->getString("frame"));
        data->setSupplier(resultSet->getString("supplier"));
        data->setTime(resultSet->getString("time"));
        data->setNumber(resultSet->getString("number"));
        data->setTotal(resultSet->getDouble("total"));
        data->setActual(resultSet->getDouble("actual"));
        data->setArrival(resultSet->getString("arrival"));
        data->setExamine(resultSet->getInt("examine"));
        data->setState(resultSet->getInt("state"));
        data->setData(resultSet->getString("data"));

        // ==================== 商品信息 (来自 bor_info 表) ====================
        data->setGoods(resultSet->getString("goods"));
        data->setAttr(resultSet->getString("attr"));
        data->setUnit(resultSet->getString("unit"));
        data->setWarehouse(resultSet->getString("warehouse"));
        data->setPrice(resultSet->getDouble("price"));
        data->setNums(resultSet->getDouble("nums"));
        data->setDiscount(resultSet->getDouble("discount"));
        data->setDsc(resultSet->getDouble("dsc"));
        data->setInfoTotal(resultSet->getDouble("info_total"));
        data->setTax(resultSet->getDouble("tax"));
        data->setTat(resultSet->getDouble("tat"));
        data->setTpt(resultSet->getDouble("tpt"));
        data->setInfoData(resultSet->getString("info_data"));
        data->setHandle(resultSet->getDouble("handle"));

        // ==================== 关联表信息 ====================
        data->setSupplierName(resultSet->getString("supplier_name"));
        data->setGoodsName(resultSet->getString("goods_name"));
        data->setGoodsSpec(resultSet->getString("goods_spec"));
        data->setWarehouseName(resultSet->getString("warehouse_name"));

        // ==================== 计算字段 ====================
        data->setUnreceivedNums(resultSet->getDouble("unreceived_nums"));
        data->setUnreceivedAmount(resultSet->getDouble("unreceived_amount"));
        data->setCompletionStatus(resultSet->getString("completion_status"));
        data->setReceivedRate(resultSet->getDouble("received_rate"));

        return data;
    }
};

#endif // PROCUREMENT_ORDER_TRACKING_MAPPER_H