#include "ProcurementOrderTrackingDAO.h"
#include <sstream>

uint64_t ProcurementOrderTrackingDAO::count(const ProcurementOrderTrackingQuery::Wrapper& query)
{
    SqlParams params;
    std::stringstream sqlCondition;

    // 修复：COUNT查询应该只查主表，避免INNER JOIN过滤掉没有明细的订单
    // 对于商品搜索，使用子查询方式
    if (query->goods && !query->goods.getValue("").empty())
    {
        // 如果有商品搜索条件，使用子查询找出包含该商品的订单ID
        std::string goodsLike = "%" + query->goods.getValue("") + "%";
        sqlCondition << "SELECT COUNT(DISTINCT b.id) as total "
                     << "FROM bor b "
                     << "WHERE b.id IN ("
                     << "    SELECT DISTINCT bi.pid "
                     << "    FROM bor_info bi "
                     << "    LEFT JOIN goods g ON bi.goods = g.id "
                     << "    WHERE g.name LIKE ?"
                     << ")";

        SQLPARAMS_PUSH(params, "s", std::string, goodsLike);

        // 添加其他查询条件（除了商品条件）
        std::string additionalConditions = buildAdditionalCountConditions(query, params, true); // true表示跳过商品条件
        if (!additionalConditions.empty())
        {
            sqlCondition << " AND b.id IN ("
                         << "    SELECT id FROM bor b2 WHERE 1=1" << additionalConditions
                         << ")";
        }
    }
    else
    {
        // 没有商品搜索条件，直接查询主表
        sqlCondition << "SELECT COUNT(*) as total FROM bor b WHERE 1=1";

        // 添加查询条件
        std::string additionalConditions = buildAdditionalCountConditions(query, params, false);
        sqlCondition << additionalConditions;
    }

    // 添加权限过滤条件（TODO: 根据实际权限系统实现）
    sqlCondition << buildPermissionConditions(params);

    std::string sql = sqlCondition.str();
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrProcurementOrderTrackingViewDO> ProcurementOrderTrackingDAO::selectWithPage(
    const ProcurementOrderTrackingQuery::Wrapper& query,
    uint32_t pageIndex,
    uint32_t pageSize)
{
    SqlParams params;

    // 构建基础查询 - 包含所有必要的字段和表连接
    std::stringstream sql;
    sql << buildBaseQuery();

    // 添加查询条件 - 动态构建WHERE子句，支持多种筛选条件
    std::string whereClause = queryConditionBuilder(query, params);
    sql << whereClause;

    // 修复：添加权限过滤条件
    sql << buildPermissionConditions(params);

    // 添加排序 - 根据用户选择的排序类型进行排序，默认按时间降序
    std::string orderClause = buildOrderClause(query->type.getValue(0));
    sql << orderClause;

    // 添加分页 - MySQL LIMIT语法，从(pageIndex-1)*pageSize开始，取pageSize条记录
    sql << " LIMIT " << ((pageIndex - 1) * pageSize) << ", " << pageSize;

    // 使用Mapper将结果集映射为DO对象
    ProcurementOrderTrackingMapper mapper;
    //std::cout << sql.str() << std::endl;
    return sqlSession->executeQuery<PtrProcurementOrderTrackingViewDO>(sql.str(), mapper, params);
}

inline std::string ProcurementOrderTrackingDAO::queryConditionBuilder(
    const ProcurementOrderTrackingQuery::Wrapper& query,
    SqlParams& params)
{
    std::stringstream sqlCondition;
    sqlCondition << " WHERE 1=1";

    // 供应商筛选
    if (query->supplier)
    {
        sqlCondition << " AND b.supplier = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
    }

    // 修复：商品名称模糊搜索，支持名称和拼音搜索
    if (query->goods)
    {
        std::string goodsLike = "%" + query->goods.getValue("") + "%";
        sqlCondition << " AND (g.name LIKE ? OR g.py LIKE ?)";
        SQLPARAMS_PUSH(params, "s", std::string, goodsLike);
        SQLPARAMS_PUSH(params, "s", std::string, goodsLike);
    }

    // 单据编号模糊搜索
    if (query->number)
    {
        sqlCondition << " AND b.number LIKE ?";
        std::string numberLike = "%" + query->number.getValue("") + "%";
        SQLPARAMS_PUSH(params, "s", std::string, numberLike);
    }

    // 入库状态筛选
    if (query->state && !query->state.getValue("").empty())
    {
        try {
            int stateValue = std::stoi(query->state.getValue(""));
            sqlCondition << " AND b.state = ?";
            SQLPARAMS_PUSH(params, "i", int32_t, stateValue);
        } catch (const std::exception& e) {
            // 如果转换失败，忽略这个条件
        }
    }

    // 单据时间范围筛选
    if (query->startTime)
    {
        sqlCondition << " AND b.time >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime)
    {
        sqlCondition << " AND b.time <= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }

    // 到货时间范围筛选
    if (query->startArrival)
    {
        sqlCondition << " AND b.arrival >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->startArrival.getValue(""));
    }
    if (query->endArrival)
    {
        sqlCondition << " AND b.arrival <= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->endArrival.getValue(""));
    }

    // 仓库筛选
    if (query->warehouse)
    {
        sqlCondition << " AND bi.warehouse = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->warehouse.getValue(""));
    }

    return sqlCondition.str();
}

inline std::string ProcurementOrderTrackingDAO::buildBaseQuery()
{
    return "SELECT "
           "    b.id, b.frame, b.supplier, b.time, b.number, b.total, b.actual, "
           "    b.arrival, b.examine, b.state, b.data, "
           "    bi.goods, bi.attr, bi.unit, bi.warehouse, bi.price, bi.nums, bi.total as info_total, bi.handle, "
           "    bi.discount, bi.dsc, bi.tax, bi.tat, bi.tpt, bi.data as info_data, "
           "    s.name as supplier_name, "
           "    g.name as goods_name, g.spec as goods_spec, "
           "    w.name as warehouse_name, "
           "    (bi.nums - COALESCE(bi.handle, 0)) as unreceived_nums, "
           "    (bi.nums * bi.price - COALESCE(bi.handle * bi.price, 0)) as unreceived_amount, "
           "    CASE "
           "        WHEN bi.nums = COALESCE(bi.handle, 0) THEN 'completed' "
           "        WHEN bi.handle > 0 THEN 'partial' "
           "        ELSE 'pending' "
           "    END as completion_status, "
           "    CASE "
           "        WHEN bi.nums > 0 THEN ROUND(COALESCE(bi.handle, 0) / bi.nums * 100, 2) "
           "        ELSE 0 "
           "    END as received_rate "
           "FROM bor b "
           "JOIN bor_info bi ON b.id = bi.pid "
           "LEFT JOIN supplier s ON b.supplier = s.id "
           "LEFT JOIN goods g ON bi.goods = g.id "
           "LEFT JOIN warehouse w ON bi.warehouse = w.id ";
}

inline std::string ProcurementOrderTrackingDAO::buildOrderClause(int32_t type)
{
    switch (type)
    {
    case 1: // 按商品名称排序
        return " ORDER BY g.name ASC, b.time DESC";
    case 2: // 按供应商排序
        return " ORDER BY s.name ASC, b.time DESC";
    case 3: // 按未入库数量排序（降序）
        return " ORDER BY unreceived_nums DESC, b.time DESC";
    case 4: // 按订单金额排序（降序）
        return " ORDER BY b.total DESC, b.time DESC";
    case 0: // 按单据时间排序（默认）
    default:
        return " ORDER BY b.time DESC, b.id DESC";
    }
}

inline std::string ProcurementOrderTrackingDAO::buildAdditionalCountConditions(
    const ProcurementOrderTrackingQuery::Wrapper& query,
    SqlParams& params,
    bool skipGoods)
{
    std::stringstream sqlCondition;

    // 供应商筛选
    if (query->supplier)
    {
        sqlCondition << " AND supplier = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
    }

    // 单据编号模糊搜索
    if (query->number)
    {
        sqlCondition << " AND number LIKE ?";
        std::string numberLike = "%" + query->number.getValue("") + "%";
        SQLPARAMS_PUSH(params, "s", std::string, numberLike);
    }

    // 入库状态筛选
    if (query->state && !query->state.getValue("").empty())
    {
        try {
            int stateValue = std::stoi(query->state.getValue(""));
            sqlCondition << " AND state = ?";
            SQLPARAMS_PUSH(params, "i", int32_t, stateValue);
        } catch (const std::exception& e) {
            // 如果转换失败，忽略这个条件
        }
    }

    // 单据时间范围筛选
    if (query->startTime)
    {
        sqlCondition << " AND time >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime)
    {
        sqlCondition << " AND time <= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }

    // 到货时间范围筛选
    if (query->startArrival)
    {
        sqlCondition << " AND arrival >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->startArrival.getValue(""));
    }
    if (query->endArrival)
    {
        sqlCondition << " AND arrival <= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->endArrival.getValue(""));
    }

    return sqlCondition.str();
}

inline std::string ProcurementOrderTrackingDAO::buildPermissionConditions(SqlParams& params)
{
    std::stringstream sqlCondition;

    // TODO: 根据实际权限系统实现
    // 这里应该添加组织权限和数据权限过滤条件
    // 例如：
    // sqlCondition << " AND frame IN (?, ?, ?)";
    // SQLPARAMS_PUSH(params, "s", std::string, "org1");
    // SQLPARAMS_PUSH(params, "s", std::string, "org2");
    // SQLPARAMS_PUSH(params, "s", std::string, "org3");

    return sqlCondition.str();
}