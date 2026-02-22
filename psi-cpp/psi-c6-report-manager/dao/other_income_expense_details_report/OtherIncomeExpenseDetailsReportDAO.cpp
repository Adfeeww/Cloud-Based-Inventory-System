#include "stdafx.h"
#include "OtherIncomeExpenseDetailsReportDAO.h"
#include "OtherIncomeExpenseDetailsReportMapper.h"

#include <sstream>

using namespace std;

// 构建查询条件（修复时间范围、字段类型、表字段匹配问题）
std::string OtherIncomeExpenseDetailsReportDAO::queryConditionBuilder(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query, SqlParams& params)
{
    std::stringstream sqlCondition;
    sqlCondition << " WHERE 1=1";  // 基础占位条件

    // 1. 单据类型筛选（0=收入单，1=支出单，未指定则查全部）
    if (query && query->type)
    {
        int typeVal = query->type.getValue(-1);
        if (typeVal == 0)
        {
            sqlCondition << " AND main.type = 0";  // 仅收入单
        }
        else if (typeVal == 1)
        {
            sqlCondition << " AND main.type = 1";  // 仅支出单
        }
        // 未指定type则不额外添加条件（默认查全部）
    }

    // 2. 单据编号筛选（精确匹配）
    if (query && query->number)
    {
        std::string numberVal = query->number.getValue("");
        if (!numberVal.empty())
        {
            sqlCondition << " AND main.number = ?";
            SQLPARAMS_PUSH(params, "s", std::string, numberVal);
        }
    }

    // 3. 单据时间范围筛选（>=开始时间 && <=结束时间）
    if (query && query->startTime)
    {
        std::string startTimeVal = query->startTime.getValue("");
        if (!startTimeVal.empty())
        {
            sqlCondition << " AND main.time >= ?";
            SQLPARAMS_PUSH(params, "s", std::string, startTimeVal + " 00:00:00");
        }
    }
    if (query && query->endTime)
    {
        std::string endTimeVal = query->endTime.getValue("");
        if (!endTimeVal.empty())
        {
            sqlCondition << " AND main.time <= ?";
            SQLPARAMS_PUSH(params, "s", std::string, endTimeVal + " 23:59:59");
        }
    }

    // 4. 收支类别筛选（关联详情表）
    if (query && query->iet)
    {
        std::string ietVal = query->iet.getValue("");
        if (!ietVal.empty())
        {
            sqlCondition << " AND main.iet = ?";
            SQLPARAMS_PUSH(params, "s", std::string, ietVal);
        }
    }

    // 5. 结算账户筛选（精确匹配）
    if (query && query->account)
    {
        std::string accountVal = query->account.getValue("");
        if (!accountVal.empty())
        {
            sqlCondition << " AND main.account = ?";
            SQLPARAMS_PUSH(params, "s", std::string, accountVal);
        }
    }

    // 6. 备注信息筛选（模糊匹配）
    if (query && query->data)
    {
        std::string dataVal = query->data.getValue("");
        if (!dataVal.empty())
        {
            sqlCondition << " AND main.data LIKE ?";
            SQLPARAMS_PUSH(params, "s", std::string, "%" + dataVal + "%");
        }
    }

    return sqlCondition.str();
}

// 统计符合条件的总条数（修复表关联和统计逻辑）
uint64_t OtherIncomeExpenseDetailsReportDAO::count(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(DISTINCT CONCAT(main.type, '_', main.id)) "  //以info详情表id和type联合唯一标识一条记录
        "FROM ("
        "   SELECT "
        "   ii.id, "
        "   0 AS type, "  // 收入单type=0（对应Mapper第2列的int值）
        "   i.frame, "
        "   i.customer AS contact_unit, "  // 收入单往来单位=customer
        "   i.time, "
        "   i.number, "
        "   ii.iet, "
        "   i.total AS ice_total, "  // 收入金额取自ice.total
        "   0.0000 AS oce_total, "  // 支出金额填0
        "   i.account, "
        "   i.data "
        "   FROM ice i INNER JOIN ice_info ii ON i.id = ii.pid "
        "   UNION ALL "
        // 支出单数据（oce+oce_info）
        "   SELECT "
        "   oi.id, "
        "   1 AS type, "  // 支出单type=1（对应Mapper第2列的int值）
        "   o.frame, "
        "   o.supplier AS contact_unit, "  // 支出单往来单位=supplier
        "   o.time, "
        "   o.number, "
        "   oi.iet, "
        "   0.0000 AS ice_total, "  // 收入金额填0
        "   o.total AS oce_total, "  // 支出金额取自oce.total
        "   o.account, "
        "   o.data "
        "   FROM oce o INNER JOIN oce_info oi ON o.id = oi.pid "
        ") AS main "
        /*"INNER JOIN ("
        "   SELECT ii.id, ii.pid FROM ice_info ii "
        "   UNION ALL "
        "   SELECT oi.id, oi.pid FROM oce_info oi "
        ") AS detail ON main.id = detail.pid "*/;

    sql += queryConditionBuilder(query, params);

    return sqlSession->executeQueryNumerical(sql, params);
}

// 分页查询收支明细（修复字段缺失、表关联、分页参数问题）
std::list<OtherIncomeExpenseDetailsReportViewDO> OtherIncomeExpenseDetailsReportDAO::selectWithPage(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query)
{
    if (!query)
    {
        return {};
    }

    SqlParams params;
    // SQL查询列顺序严格对应Mapper中的取值索引（1-11）
    std::string sql = "SELECT "
        "main.id, "
        "main.type, "
        "main.frame, "
        "main.contact_unit, "
        "DATE_FORMAT(main.time, '%Y-%m-%d %H:%i:%s'), "
        "main.number, "
        "main.iet, "            //直接使用main子查询已关联的iet，无需额外关联
        "main.ice_total, "
        "main.oce_total, "
        "main.account, "
        "main.data "
        "FROM ("
        // 收入单数据（ice+ice_info）
        "   SELECT "
        "   i.id, "
        "   0 AS type, "  // 收入单type=0（对应Mapper第2列的int值）
        "   i.frame, "
        "   i.customer AS contact_unit, "  // 收入单往来单位=customer
        "   i.time, "
        "   i.number, "
        "   ii.iet, "
        "   i.total AS ice_total, "  // 收入金额取自ice.total
        "   0.0000 AS oce_total, "  // 支出金额填0
        "   i.account, "
        "   i.data "
        "   FROM ice i INNER JOIN ice_info ii ON i.id = ii.pid "
        "   UNION ALL "
        // 支出单数据（oce+oce_info）
        "   SELECT "
        "   o.id, "
        "   1 AS type, "  // 支出单type=1（对应Mapper第2列的int值）
        "   o.frame, "
        "   o.supplier AS contact_unit, "  // 支出单往来单位=supplier
        "   o.time, "
        "   o.number, "
        "   oi.iet, "
        "   0.0000 AS ice_total, "  // 收入金额填0
        "   o.total AS oce_total, "  // 支出金额取自oce.total
        "   o.account, "
        "   o.data "
        "   FROM oce o INNER JOIN oce_info oi ON o.id = oi.pid "
        ") AS main ";

    // 拼接筛选条件
    sql += queryConditionBuilder(query, params);

    // 排序（确保顺序稳定，不影响列索引）
    sql += " ORDER BY main.time DESC, main.type DESC, main.id DESC ";

    // 分页逻辑（页码从1开始，默认页大小20）
    int pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
    int pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
    int offset = (pageIndex - 1) * pageSize;
    sql += " LIMIT ?, ?";
    SQLPARAMS_PUSH(params, "i", int, offset);
    SQLPARAMS_PUSH(params, "i", int, pageSize);

    // 执行查询并映射结果
    return sqlSession->executeQuery<OtherIncomeExpenseDetailsReportViewDO>(sql, OtherIncomeExpenseDetailsReportMapper(), params);
}
