#pragma once

#ifndef PROCUREMENT_ORDER_TRACKING_DAO_H
#define PROCUREMENT_ORDER_TRACKING_DAO_H

#include "BaseDAO.h"
#include "ProcurementOrderTrackingMapper.h"
#include "../../domain/query/procurement_order_tracking/ProcurementOrderTrackingQuery.h"
#include "../../domain/do/procurement_order_tracking/ProcurementOrderTrackingDO.h"

/**
 * 采购订单跟踪表数据访问对象
 *
 * 功能说明：
 * - 提供采购订单跟踪数据的查询、统计等功能
 * - 支持多维度筛选和排序
 * - 包含计算字段（未入库数量、金额、完成状态等）
 *
 * 数据库表说明：
 * - bor: 采购订单主表
 * - bor_info: 采购订单明细表
 * - supplier: 供应商表
 * - goods: 商品表
 * - warehouse: 仓库表
 *
 * 索引建议：
 * - bor: INDEX idx_time (time), INDEX idx_supplier (supplier), INDEX idx_number (number)
 * - bor_info: INDEX idx_pid (pid), INDEX idx_goods (goods), INDEX idx_warehouse (warehouse)
 * - supplier: PRIMARY KEY (id), INDEX idx_name (name)
 * - goods: PRIMARY KEY (id), INDEX idx_name (name)
 * - warehouse: PRIMARY KEY (id), INDEX idx_name (name)
 */
class ProcurementOrderTrackingDAO : public BaseDAO
{
public:
    /**
     * 统计符合条件的采购订单跟踪记录数量
     * @param query 查询条件对象，包含供应商、商品、时间范围等筛选条件
     * @return 符合条件的记录总数
     */
    uint64_t count(const ProcurementOrderTrackingQuery::Wrapper& query);

    /**
     * 分页查询采购订单跟踪数据
     *
     * 支持的查询条件：
     * - 供应商ID筛选
     * - 商品名称模糊搜索
     * - 单据编号模糊搜索
     * - 入库状态筛选
     * - 单据时间范围筛选
     * - 到货时间范围筛选
     * - 仓库ID筛选
     *
     * 支持的排序方式：
     * - 0: 按单据时间排序（默认）
     * - 1: 按商品名称排序
     * - 2: 按供应商排序
     * - 3: 按未入库数量排序
     * - 4: 按订单金额排序
     *
     * 计算字段：
     * - unreceived_nums: 未入库数量 = 订单数量 - 已入库数量
     * - unreceived_amount: 未入库金额 = (订单数量 - 已入库数量) * 单价
     * - completion_status: 完成状态（已入库/部分入库/未入库）
     * - received_rate: 入库比例 = (已入库数量 / 订单数量) * 100%
     *
     * @param query 查询条件对象
     * @param pageIndex 页码索引（从1开始）
     * @param pageSize 每页记录数量
     * @return 采购订单跟踪记录列表
     */
    std::list<PtrProcurementOrderTrackingViewDO> selectWithPage(
        const ProcurementOrderTrackingQuery::Wrapper& query,
        uint32_t pageIndex,
        uint32_t pageSize);

private:
    /**
     * 构建查询条件SQL
     *
     * 处理的查询条件：
     * - 供应商筛选（精确匹配）
     * - 商品名称模糊搜索（LIKE）
     * - 单据编号模糊搜索（LIKE）
     * - 入库状态筛选（精确匹配，带异常处理）
     * - 单据时间范围筛选（>= 和 <=）
     * - 到货时间范围筛选（>= 和 <=）
     * - 仓库筛选（精确匹配）
     *
     * @param query 查询条件对象
     * @param params SQL参数容器，用于防止SQL注入
     * @return WHERE条件SQL语句
     */
    inline std::string queryConditionBuilder(
        const ProcurementOrderTrackingQuery::Wrapper& query,
        SqlParams& params);

    /**
     * 构建基础查询SQL
     *
     * 包含的表连接：
     * - bor b: 采购订单主表
     * - bor_info bi: 采购订单明细表（INNER JOIN）
     * - supplier s: 供应商表（LEFT JOIN）
     * - goods g: 商品表（LEFT JOIN）
     * - warehouse w: 仓库表（LEFT JOIN）
     *
     * @return 完整的查询SQL语句，包含所有必要字段和表连接
     */
    inline std::string buildBaseQuery();

    /**
     * 构建排序SQL
     *
     * 支持的排序类型：
     * - 0: 按单据时间排序（默认，降序）
     * - 1: 按商品名称排序（升序，时间作为次要排序）
     * - 2: 按供应商排序（升序，时间作为次要排序）
     * - 3: 按未入库数量排序（降序，时间作为次要排序）
     * - 4: 按订单金额排序（降序，时间作为次要排序）
     *
     * @param type 排序类型
     * @return ORDER BY子句
     */
    inline std::string buildOrderClause(int32_t type);

    /**
     * 构建COUNT查询的附加条件
     *
     * @param query 查询条件对象
     * @param params SQL参数容器
     * @param skipGoods 是否跳过商品条件
     * @return WHERE条件SQL语句
     */
    inline std::string buildAdditionalCountConditions(
        const ProcurementOrderTrackingQuery::Wrapper& query,
        SqlParams& params,
        bool skipGoods);

    /**
     * 构建权限过滤条件
     *
     * @param params SQL参数容器
     * @return 权限过滤SQL语句
     */
    inline std::string buildPermissionConditions(SqlParams& params);
};

#endif // PROCUREMENT_ORDER_TRACKING_DAO_H