#include "stdafx.h"
#include "ContactUnitArrearsReportDAO.h"
#include "ContactUnitArrearsReportMapper.h"

#include <sstream>

// 条件构建器：修正字段名、补充表别名、调整时间范围逻辑、移除错误排序条件
std::string ContactUnitArrearsReportDAO::queryConditionBuilder(const ContactUnitArrearsReportQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream sqlCondition;
    sqlCondition << " WHERE 1=1";  // 占位条件，便于拼接 AND

    // 1. 单位名称筛选（模糊匹配，支持输入关键词查询）
    if (query && query->name)
    {
        std::string nameVal = query->name.getValue("");
        if (!nameVal.empty())
        {
            sqlCondition << " AND t.name LIKE ?";
            SQLPARAMS_PUSH(params, "s", std::string, "%" + nameVal + "%");  // 前后模糊匹配
        }
    }

    // 2. 单位编号筛选（精确匹配，适合按编号精准查询）
    if (query && query->number)
    {
        std::string numberVal = query->number.getValue("");
        if (!numberVal.empty())
        {
            sqlCondition << " AND t.number = ?";
            SQLPARAMS_PUSH(params, "s", std::string, numberVal);
        }
    }

    // 3. 单位类型筛选（0=客户，1=供应商，未指定则查全部）
    if (query && query->contactType)
    {
        int contactTypeVal = query->contactType.getValue(-1);
        if (contactTypeVal == 0)
        {
            sqlCondition << " AND t.type = 0";  // 仅查客户
        }
        else if (contactTypeVal == 1)
        {
            sqlCondition << " AND t.type = 1";  // 仅查供应商
        }
        // 其他值不筛选，默认查全部类型
    }

    // 4. 备注信息筛选（模糊匹配，支持关键词查询备注内容）
    if (query && query->data)
    {
        std::string dataVal = query->data.getValue("");
        if (!dataVal.empty())
        {
            // 兼容备注为NULL的情况，用IFNULL转换，避免NULL值不参与匹配
            sqlCondition << " AND IFNULL(t.data, '') LIKE ?";
            SQLPARAMS_PUSH(params, "s", std::string, "%" + dataVal + "%");  // 前后模糊匹配
        }
    }

    return sqlCondition.str();
}

// 统计符合条件的记录数（去重，避免重复计数）
uint64_t ContactUnitArrearsReportDAO::count(const ContactUnitArrearsReportQuery::Wrapper& query)
{
    SqlParams params;
    // 子查询获取客户+供应商合并数据，统计distinct单位ID（确保一个单位只计数一次）
    std::string sql = "SELECT COUNT(DISTINCT t.id) "
        "FROM ("
        "   SELECT id, 0 AS type, name, number, balance AS receivableBal, 0.0000 AS payableBal, data FROM customer "
        "   UNION ALL "
        "   SELECT id, 1 AS type, name, number, 0.0000 AS receivableBal, balance AS payableBal, data FROM supplier "
        ") t ";
    sql += queryConditionBuilder(query, params);

    // 执行查询，返回数值结果
    return sqlSession->executeQueryNumerical(sql, params);
}

// 分页查询（补充完整字段、关联表、修正分页逻辑）
std::list<ContactUnitArrearsReportViewDO> ContactUnitArrearsReportDAO::selectWithPage(const ContactUnitArrearsReportQuery::Wrapper& query)
{
    if (!query)
    {
        return {};  // Query为空，返回空列表
    }

    SqlParams params;
    // 1. 基础SQL：合并客户表和供应商表数据，字段与ViewDO严格对齐
    std::string sql = "SELECT "
        "t.id, "
        "t.type, "
        "t.name, "
        "t.number, "
        "t.receivableBal, "
        "t.payableBal, "
        "t.data "
        "FROM ("
        "   SELECT "
        "       id, "
        "       0 AS type, "
        "       name, "
        "       number, "
        "       balance AS receivableBal, "
        "       0.0000 AS payableBal, "
        "       data "
        "   FROM customer "
        "   UNION ALL "
        "   SELECT "
        "       id, "
        "       1 AS type, "
        "       name, "
        "       number, "
        "       0.0000 AS receivableBal, "
        "       balance AS payableBal, "
        "       data "
        "   FROM supplier "
        ") t ";

    // 2. 拼接筛选条件
    sql += queryConditionBuilder(query, params);

    // 3. 排序逻辑（最常用：先按单位类型升序（客户在前、供应商在后），再按欠款金额降序）
    sql += " ORDER BY t.type ASC, CASE WHEN t.type=0 THEN t.receivableBal ELSE t.payableBal END DESC";

    // 4. 分页逻辑：页码从1开始，适配PageQuery默认值
    int pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
    int pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
    int offset = (pageIndex - 1) * pageSize;
    sql += " LIMIT ?, ?";
    SQLPARAMS_PUSH(params, "i", int, offset);     // 偏移量
    SQLPARAMS_PUSH(params, "i", int, pageSize);   // 每页条数

    // 5. 执行查询，通过Mapper映射为ViewDO列表
    return sqlSession->executeQuery<ContactUnitArrearsReportViewDO>(sql, ContactUnitArrearsReportMapper(), params);
}
