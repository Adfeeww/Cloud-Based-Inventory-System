#pragma once

#ifndef PROCUREMENT_ORDER_TRACKING_DO_H
#define PROCUREMENT_ORDER_TRACKING_DO_H

#include "../DoInclude.h"

/**
 * 采购订单跟踪表视图DO对象
 * 用于存储采购订单跟踪的复合数据，包含基础信息和计算字段
 */
class ProcurementOrderTrackingViewDO : public BaseDO
{
    // ==================== 基础订单信息 (来自 bor 表) ====================
    MYSQL_SYNTHESIZE(string, id, Id);                    // 订单ID
    MYSQL_SYNTHESIZE(string, frame, Frame);             // 所属组织
    MYSQL_SYNTHESIZE(string, supplier, Supplier);       // 供应商ID
    MYSQL_SYNTHESIZE(string, time, Time);               // 单据时间
    MYSQL_SYNTHESIZE(string, number, Number);           // 单据编号
    MYSQL_SYNTHESIZE(double, total, Total);             // 单据金额
    MYSQL_SYNTHESIZE(double, actual, Actual);           // 实际金额
    MYSQL_SYNTHESIZE(string, arrival, Arrival);         // 到货时间
    MYSQL_SYNTHESIZE(int, examine, Examine);            // 审核状态
    MYSQL_SYNTHESIZE(int, state, State);                // 入库状态
    MYSQL_SYNTHESIZE(string, data, Data);               // 备注信息

    // ==================== 商品信息 (来自 bor_info 表) ====================
    MYSQL_SYNTHESIZE(string, goods, Goods);             // 商品ID
    MYSQL_SYNTHESIZE(string, attr, Attr);               // 辅助属性
    MYSQL_SYNTHESIZE(string, unit, Unit);               // 单位
    MYSQL_SYNTHESIZE(string, warehouse, Warehouse);     // 仓库ID
    MYSQL_SYNTHESIZE(double, price, Price);             // 单价
    MYSQL_SYNTHESIZE(double, nums, Nums);               // 数量
    MYSQL_SYNTHESIZE(double, discount, Discount);       // 折扣率
    MYSQL_SYNTHESIZE(double, dsc, Dsc);                 // 折扣额
    MYSQL_SYNTHESIZE(double, infoTotal, InfoTotal);         // 金额(详情)
    MYSQL_SYNTHESIZE(double, tax, Tax);                 // 税率
    MYSQL_SYNTHESIZE(double, tat, Tat);                 // 税额
    MYSQL_SYNTHESIZE(double, tpt, Tpt);                 // 价税合计
    MYSQL_SYNTHESIZE(string, infoData, InfoData);       // 备注信息(详情)
    MYSQL_SYNTHESIZE(double, handle, Handle);           // 入库数量

    // ==================== 关联表信息 ====================
    MYSQL_SYNTHESIZE(string, supplierName, SupplierName); // 供应商名称
    MYSQL_SYNTHESIZE(string, goodsName, GoodsName);       // 商品名称
    MYSQL_SYNTHESIZE(string, goodsSpec, GoodsSpec);       // 商品规格
    MYSQL_SYNTHESIZE(string, warehouseName, WarehouseName); // 仓库名称

    // ==================== 计算字段 ====================
    MYSQL_SYNTHESIZE(double, unreceivedNums, UnreceivedNums);     // 未入库数量
    MYSQL_SYNTHESIZE(double, unreceivedAmount, UnreceivedAmount); // 未入库金额
    MYSQL_SYNTHESIZE(string, completionStatus, CompletionStatus); // 完成状态
    MYSQL_SYNTHESIZE(double, receivedRate, ReceivedRate);         // 入库比例

public:
    ProcurementOrderTrackingViewDO() : BaseDO("procurement_order_tracking_view")
    {
        // 基础订单信息字段
        MYSQL_ADD_FIELD("id", "s", id);
        MYSQL_ADD_FIELD("frame", "s", frame);
        MYSQL_ADD_FIELD("supplier", "s", supplier);
        MYSQL_ADD_FIELD("time", "s", time);
        MYSQL_ADD_FIELD("number", "s", number);
        MYSQL_ADD_FIELD("total", "d", total);
        MYSQL_ADD_FIELD("actual", "d", actual);
        MYSQL_ADD_FIELD("arrival", "s", arrival);
        MYSQL_ADD_FIELD("examine", "i", examine);
        MYSQL_ADD_FIELD("state", "i", state);
        MYSQL_ADD_FIELD("data", "s", this->data);

        // 商品信息字段
        MYSQL_ADD_FIELD("goods", "s", goods);
        MYSQL_ADD_FIELD("attr", "s", attr);
        MYSQL_ADD_FIELD("unit", "s", unit);
        MYSQL_ADD_FIELD("warehouse", "s", warehouse);
        MYSQL_ADD_FIELD("price", "d", price);
        MYSQL_ADD_FIELD("nums", "d", nums);
        MYSQL_ADD_FIELD("discount", "d", discount);
        MYSQL_ADD_FIELD("dsc", "d", dsc);
        MYSQL_ADD_FIELD("info_total", "d", infoTotal);
        MYSQL_ADD_FIELD("tax", "d", tax);
        MYSQL_ADD_FIELD("tat", "d", tat);
        MYSQL_ADD_FIELD("tpt", "d", tpt);
        MYSQL_ADD_FIELD("info_data", "s", this->infoData);
        MYSQL_ADD_FIELD("handle", "d", handle);

        // 关联表字段
        MYSQL_ADD_FIELD("supplier_name", "s", supplierName);
        MYSQL_ADD_FIELD("goods_name", "s", goodsName);
        MYSQL_ADD_FIELD("goods_spec", "s", goodsSpec);
        MYSQL_ADD_FIELD("warehouse_name", "s", warehouseName);

        // 计算字段
        MYSQL_ADD_FIELD("unreceived_nums", "d", unreceivedNums);
        MYSQL_ADD_FIELD("unreceived_amount", "d", unreceivedAmount);
        MYSQL_ADD_FIELD("completion_status", "s", completionStatus);
        MYSQL_ADD_FIELD("received_rate", "d", receivedRate);
    }
};

// 为视图DO定义智能指针类型
typedef std::shared_ptr<ProcurementOrderTrackingViewDO> PtrProcurementOrderTrackingViewDO;

#endif // PROCUREMENT_ORDER_TRACKING_DO_H