#include "stdafx.h"
#include "AccountsReceivableDetailReportDAO.h"
#include "AccountsReceivableDetailReportMapper.h"

#include <sstream>

// 条件构建器：修正字段名、补充表别名、调整时间范围逻辑、移除错误排序条件
std::string AccountsReceivableDetailReportDAO::queryConditionBuilder(const AccountsReceivableDetailReportQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream sqlCondition;
    sqlCondition << " WHERE 1=1";  // 占位条件，便于拼接 AND
    // 1. 客户名称筛选（模糊匹配，支持输入关键词查询）
    if (query && query->customer)
    {
        std::string customerVal = query->customer.getValue("");
        if (!customerVal.empty())
        {
            sqlCondition << " AND c.name LIKE ?";
            SQLPARAMS_PUSH(params, "s", std::string, "%" + customerVal + "%");
        }
    }
    // 2. 单据时间范围筛选
    if (query && query->startTime)
    {
        std::string startTimeVal = query->startTime.getValue("");
        if (!startTimeVal.empty())
        {
            sqlCondition << " AND bd.time >= ?";
            SQLPARAMS_PUSH(params, "s", std::string, startTimeVal);
        }
    }
    if (query && query->endTime)
    {
        std::string endTimeVal = query->endTime.getValue("");
        if (!endTimeVal.empty())
        {
            sqlCondition << " AND bd.time <= ?";
            SQLPARAMS_PUSH(params, "s", std::string, endTimeVal + " 23:59:59");
        }
    }

    return sqlCondition.str();
}

// 统计符合条件的记录数
uint64_t AccountsReceivableDetailReportDAO::count(const AccountsReceivableDetailReportQuery::Wrapper& query)
{
    SqlParams params;
    // 直接构建查询SQL，统计符合条件的记录数
    std::string sql = R"(
        SELECT COUNT(*) FROM (
            SELECT 
                bd.id,
                c.name,
                bd.type,
                bd.frame,
                DATE_FORMAT(bd.time, '%Y-%m-%d %H:%i:%s'),
                bd.number,
                bd.addReceivable,
                bd.addAdvance,
                bd.arBalance,
                bd.data
            FROM (
                SELECT 
                    CONCAT(bd.customer, '_', DATE_FORMAT(bd.time, '%Y%m%d%H%i%s'), '_', bd.type, '_', bd.number) as id,
                    bd.customer,
                    bd.type,
                    bd.frame,
                    bd.time,
                    bd.number,
                    bd.addReceivable,
                    bd.addAdvance,
                    bd.data,
                    (@runningBalance := 
                        CASE 
                            WHEN @currentCustomer = bd.customer THEN 
                                @runningBalance + bd.addReceivable - bd.addAdvance
                            ELSE 
                                bd.addReceivable - bd.addAdvance
                        END
                    ) as arBalance,
                    @currentCustomer := bd.customer as current_customer_flag
                FROM (
                    SELECT @runningBalance := 0, @currentCustomer := ''
                ) vars,
                (
                    SELECT * FROM (
                        SELECT 
                            s.id, 
                            s.customer, 
                            0 AS type, 
                            s.frame, 
                            s.time, 
                            s.number, 
                            s.actual AS addReceivable, 
                            0.0000 AS addAdvance, 
                            s.data 
                        FROM sell s 
                        WHERE s.examine = 1
                        UNION ALL 
                        SELECT 
                            sr.id, 
                            sr.customer, 
                            1 AS type, 
                            sr.frame, 
                            sr.time, 
                            sr.number, 
                            -sr.actual AS addReceivable, 
                            0.0000 AS addAdvance, 
                            sr.data 
                        FROM sre sr 
                        WHERE sr.examine = 1
                        UNION ALL 
                        SELECT 
                            im.id, 
                            im.customer, 
                            2 AS type, 
                            im.frame, 
                            im.time, 
                            im.number, 
                            0.0000 AS addReceivable, 
                            im.total AS addAdvance, 
                            im.data 
                        FROM imy im 
                        WHERE im.examine = 1
                        UNION ALL 
                        SELECT 
                            ic.id, 
                            ic.customer, 
                            3 AS type, 
                            ic.frame, 
                            ic.time, 
                            ic.number, 
                            ic.actual AS addReceivable, 
                            0.0000 AS addAdvance, 
                            ic.data 
                        FROM ice ic 
                        WHERE ic.examine = 1
                    ) all_bills 
                    ORDER BY customer, time, type, number
                ) bd
            ) bd
            LEFT JOIN customer c ON bd.customer = c.id
    )";

    sql += queryConditionBuilder(query, params);

    // 3. 客户类型筛选(0:全部客户|1:欠款客户  默认0或其他值查询全部客户)
    if (query && query->custType)
    {
        int custTypeVal = query->custType.getValue(0);
        if (custTypeVal == 1) {
            sql += " HAVING bd.arBalance > 0";
        }
    }
    sql += ") AS final_result";

    // 执行查询，返回数值结果
    return sqlSession->executeQueryNumerical(sql, params);
}

// 分页查询（补充完整字段、关联表、修正分页逻辑）
std::list<AccountsReceivableDetailReportViewDO> AccountsReceivableDetailReportDAO::selectWithPage(const AccountsReceivableDetailReportQuery::Wrapper& query)
{
    if (!query)
    {
        return {};  // Query 为空，返回空列表
    }

    SqlParams params;
    // 直接构建查询SQL，字段顺序必须与Mapper严格对应
    std::string sql = R"(
        SELECT 
            bd.id,
            c.name,
            bd.type,
            bd.frame,
            DATE_FORMAT(bd.time, '%Y-%m-%d %H:%i:%s'),
            bd.number,
            bd.addReceivable,
            bd.addAdvance,
            bd.arBalance,
            bd.data
        FROM (
            SELECT 
                CONCAT(bd.customer, '_', DATE_FORMAT(bd.time, '%Y%m%d%H%i%s'), '_', bd.type, '_', bd.number) as id,
                bd.customer,
                bd.type,
                bd.frame,
                bd.time,
                bd.number,
                bd.addReceivable,
                bd.addAdvance,
                bd.data,
                (@runningBalance := 
                    CASE 
                        WHEN @currentCustomer = bd.customer THEN 
                            @runningBalance + bd.addReceivable - bd.addAdvance
                        ELSE 
                            bd.addReceivable - bd.addAdvance
                    END
                ) as arBalance,
                @currentCustomer := bd.customer as current_customer_flag
            FROM (
                SELECT @runningBalance := 0, @currentCustomer := ''
            ) vars,
            (
                SELECT * FROM (
                    SELECT 
                        s.id, 
                        s.customer, 
                        0 AS type, 
                        s.frame, 
                        s.time, 
                        s.number, 
                        s.actual AS addReceivable, 
                        0.0000 AS addAdvance, 
                        s.data 
                    FROM sell s 
                    WHERE s.examine = 1
                    UNION ALL 
                    SELECT 
                        sr.id, 
                        sr.customer, 
                        1 AS type, 
                        sr.frame, 
                        sr.time, 
                        sr.number, 
                        -sr.actual AS addReceivable, 
                        0.0000 AS addAdvance, 
                        sr.data 
                    FROM sre sr 
                    WHERE sr.examine = 1
                    UNION ALL 
                    SELECT 
                        im.id, 
                        im.customer, 
                        2 AS type, 
                        im.frame, 
                        im.time, 
                        im.number, 
                        0.0000 AS addReceivable, 
                        im.total AS addAdvance, 
                        im.data 
                    FROM imy im 
                    WHERE im.examine = 1
                    UNION ALL 
                    SELECT 
                        ic.id, 
                        ic.customer, 
                        3 AS type, 
                        ic.frame, 
                        ic.time, 
                        ic.number, 
                        ic.actual AS addReceivable, 
                        0.0000 AS addAdvance, 
                        ic.data 
                    FROM ice ic 
                    WHERE ic.examine = 1
                ) all_bills 
                ORDER BY customer, time, type, number
            ) bd
        ) bd
        LEFT JOIN customer c ON bd.customer = c.id
    )";

    sql += queryConditionBuilder(query, params);

    // 3. 客户类型筛选(0:全部客户|1:欠款客户  默认0或其他值查询全部客户)
    if (query && query->custType)
    {
        int custTypeVal = query->custType.getValue(0);
        if (custTypeVal == 1) {
            sql += " HAVING bd.arBalance > 0";
        }
    }

    // 排序逻辑：确保客户名称、单据时间升序排序
    sql += " ORDER BY c.name, bd.time, bd.type, bd.number";

    // 分页逻辑：页码从1开始，适配PageQuery默认值
    int pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
    int pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
    int offset = (pageIndex - 1) * pageSize;
    sql += " LIMIT ?, ?";
    SQLPARAMS_PUSH(params, "i", int, offset);     // 偏移量
    SQLPARAMS_PUSH(params, "i", int, pageSize);   // 每页条数

    // 执行查询，用 Mapper 映射结果
    return sqlSession->executeQuery<AccountsReceivableDetailReportViewDO>(sql, AccountsReceivableDetailReportMapper(), params);
}
