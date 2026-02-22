#ifndef _PROCUREMENT_ORDER_TRACKING_DTO_
#define _PROCUREMENT_ORDER_TRACKING_DTO_
#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

///**
// * 采购订单跟踪数据传输对象
// * 用于前端API接口数据传输，跟踪采购订单的执行状态和入库情况
// * 采用按需映射设计，扁平化结构，只包含前端展示所需的核心字段
// * 数据来源：bor表（采购订单主表）+ bor_info表（订单详情表）+ 关联表查询
// */
class ProcurementOrderTrackingDTO : public oatpp::DTO
{
    DTO_INIT(ProcurementOrderTrackingDTO,DTO);
//
    // ==================== 订单基础信息 ====================
    // 来自bor表，标识采购订单的基本属性
    API_DTO_FIELD_DEFAULT(String, frame, ZH_WORDS_GETTER("procurement_tracking.field.frame"));         // 所属组织（组织架构）
    API_DTO_FIELD_DEFAULT(String, supplier, ZH_WORDS_GETTER("procurement_tracking.field.supplier"));   // 供应商名称
    API_DTO_FIELD_DEFAULT(String, time, ZH_WORDS_GETTER("procurement_tracking.field.time"));           // 单据时间（下单日期）
    API_DTO_FIELD_DEFAULT(String, number, ZH_WORDS_GETTER("procurement_tracking.field.number"));       // 单据编号（采购订单号）
    API_DTO_FIELD_DEFAULT(String, arrival, ZH_WORDS_GETTER("procurement_tracking.field.arrival"));     // 到货日期（预计到货时间）
    API_DTO_FIELD_DEFAULT(String, data, ZH_WORDS_GETTER("procurement_tracking.field.data"));           // 备注信息（订单备注）

    // ==================== 商品信息 ====================
    // 来自bor_info表和goods表，描述采购商品的详细信息
    API_DTO_FIELD_DEFAULT(String, goodsName, ZH_WORDS_GETTER("procurement_tracking.goods.name"));      // 商品名称
    API_DTO_FIELD_DEFAULT(String, attr, ZH_WORDS_GETTER("procurement_tracking.node.attr"));            // 辅助属性（如颜色、尺寸、规格等）
    API_DTO_FIELD_DEFAULT(String, warehouse, ZH_WORDS_GETTER("procurement_tracking.warehouse.name"));  // 目标仓库（入库仓库）
    API_DTO_FIELD_DEFAULT(String, unit, ZH_WORDS_GETTER("procurement_tracking.node.unit"));            // 计量单位

    // ==================== 金额和数量信息 ====================
    // 来自bor_info表，用于成本计算和库存管理
    API_DTO_FIELD_DEFAULT(Float64, price, ZH_WORDS_GETTER("procurement_tracking.node.price"));         // 单价（采购单价）
    API_DTO_FIELD_DEFAULT(Float64, nums, ZH_WORDS_GETTER("procurement_tracking.node.nums"));           // 数量（订购数量）
    API_DTO_FIELD_DEFAULT(Float64, total, ZH_WORDS_GETTER("procurement_tracking.node.total"));         // 金额（订单金额 = 单价 × 数量）
    API_DTO_FIELD_DEFAULT(Float64, nns, ZH_WORDS_GETTER("procurement_tracking.node.nns"));             // 未入库数量（待收货数量）
    API_DTO_FIELD_DEFAULT(Float64, nmy, ZH_WORDS_GETTER("procurement_tracking.node.nmy"));             // 未入库金额（待收货金额）

    // ==================== 状态信息 ====================
    // 来自计算字段，用于跟踪订单执行进度
    API_DTO_FIELD_DEFAULT(String, state, ZH_WORDS_GETTER("procurement_tracking.field.state"));         // 入库状态（如：未入库、部分入库、全部入库等）
};

///**
// * 采购订单跟踪分页查询响应对象
// * 继承自PageDTO，包含分页信息和ProcurementOrderTrackingDTO数据列表
// * 用于前端分页展示采购订单跟踪数据，支持大量数据的分页加载
// */
class ProcurementOrderTrackingPageDTO : public PageDTO<ProcurementOrderTrackingDTO::Wrapper>
{
    DTO_INIT(ProcurementOrderTrackingPageDTO, PageDTO<ProcurementOrderTrackingDTO::Wrapper>);
};
//
#include OATPP_CODEGEN_END(DTO)
#endif