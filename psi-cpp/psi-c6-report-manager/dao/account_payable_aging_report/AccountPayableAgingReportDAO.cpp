

#include "AccountPayableAgingReportDAO.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include "AccountPayableAgingReportMapper.h"

// -----------------------------
// selectWithPage：应付款明细（整合采购单、采购退货单、付款单），分页
// 说明：
// - 按照提供的 SQL 思路：先整合所有相关业务行，统一结构 → 排序 → 窗口函数累计得到“应付款余额”
// - 结合现有映射字段命名，使用以下别名输出：
//   customer_name(供应商), category(单据类型), frame(组织，暂无置空), time(单据日期),
//   number(单据编号), cw(增加应付款), pia(增加预付款), balance(应付款余额), data(备注)
// - 过滤条件：
//   supplier（精确匹配供应商名称，可选）
//   end_date（截止日期，包含当天；时间字段按 UNIX 秒存储时以 UNIX_TIMESTAMP(?) 比较）
//   type（0=全部；1=仅欠款，即余额>0）
//  所用表：omy（入款单）、bre（采购退货单）、buy（采购单）、supplier（供应商）
std::list<AccountPayableAgingReportViewDOPtr>
AccountPayableAgingReportDAO::selectWithPage(const AccountPayableAgingReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
{
    SqlParams params;

    // 构建公共筛选片段（供应商与截止日期），注入到各子查询中
    // 注意：当未提供 supplier 时不加供应商条件；end_date 存在则统一按 <= 截止
    std::stringstream condBuy;     // buy 表条件
    std::stringstream condBre;     // bre 表条件
    std::stringstream condOmy;     // omy 表条件

    condBuy << " b.examine=1 ";
    condBre << " bre.examine=1 ";
    condOmy << " o.examine=1 ";

    if (query->supplier) {
        condBuy << " AND s.name = ?";
        condBre << " AND s.name = ?";
        condOmy << " AND s.name = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
    }
    if (query->end_date) {
        // 截止到 end_date 当天（含）
        condBuy << " AND b.time <= UNIX_TIMESTAMP(?)";
        condBre << " AND bre.time <= UNIX_TIMESTAMP(?)";
        condOmy << " AND o.time <= UNIX_TIMESTAMP(?)";
        SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
        SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
        SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
    }

    // 主体 SQL：CTE + 统一结构 + 排序 + 窗口累计（按供应商分组）
    std::stringstream sql;
    sql
        << "WITH all_detail AS (\n"
        // 采购单：增加应付款
        // 字段顺序：customer_name, category, frame, time, number, cw, pia, delta, data, sort_time
        << "    SELECT s.name AS customer_name, '采购单' AS category, '' AS frame, FROM_UNIXTIME(b.time, '%Y-%m-%d') AS time,\n"
        << "           b.number AS number, b.total AS cw, 0 AS pia, b.total AS delta, '' AS data, b.time AS sort_time\n"
        << "    FROM buy b JOIN supplier s ON b.supplier=s.id\n"
        << "    WHERE " << condBuy.str() << "\n"
        << "    UNION ALL\n"
        // 采购退货单：减少应付（取负）
        << "    SELECT s.name, '采购退货单', '' AS frame, FROM_UNIXTIME(bre.time, '%Y-%m-%d') AS time, bre.number,\n"
        << "           -bre.total AS cw, 0 AS pia, -bre.total AS delta, '', bre.time AS sort_time\n"
        << "    FROM bre bre JOIN supplier s ON bre.supplier=s.id\n"
        << "    WHERE " << condBre.str() << "\n"
        << "    UNION ALL\n"
        // 付款单：减少应付（预付款正值，余额影响取负）
        << "    SELECT s.name, '付款单', '' AS frame, FROM_UNIXTIME(o.time, '%Y-%m-%d') AS time, o.number,\n"
        << "           0 AS cw, o.total AS pia, -o.total AS delta, '', o.time AS sort_time\n"
        << "    FROM omy o JOIN supplier s ON o.supplier=s.id\n"
        << "    WHERE " << condOmy.str() << "\n"
        << "),\n"
        << "all_detail_sorted AS ( SELECT * FROM all_detail ORDER BY customer_name, sort_time, number ),\n"
        << "all_detail_with_balance AS (\n"
        // 使用窗口函数计算余额（按供应商分组，按时间顺序滚动累加）：
        // 包含视图DO的所有字段，字段名称与视图DO相同：
        // - customer_name: 供应商名称（原始值）
        // - category: 单据类型（原始值）
        // - frame: 所属组织（当前为空字符串）
        // - time: 单据时间（格式化日期字符串，原始值）
        // - number: 单据编号（原始值）
        // - cw: 增加应付款（保持原始值，不累加，用于导出明细）
        // - pia: 增加预付款（保持原始值，不累加，用于导出明细）
        // - balance: 应付款余额（delta的滚动累加值）
        // - data: 备注（原始值）
        // - rn: 标记每个供应商的最后一条记录（内部字段，不输出）
        << "    SELECT customer_name,\n"
        << "           category,\n"
        << "           frame,\n"
        << "           time,\n"
        << "           number,\n"
        << "           cw,\n"
        << "           pia,\n"
        << "           SUM(delta) OVER (PARTITION BY customer_name ORDER BY sort_time, number ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW) AS balance,\n"
        << "           data,\n"
        << "           ROW_NUMBER() OVER (PARTITION BY customer_name ORDER BY sort_time DESC, number DESC) AS rn\n"
        << "    FROM all_detail_sorted\n"
        << ")\n"
        // 最终输出：按供应商分组，每个供应商一条记录
        // - customer_name: 供应商名称
        // - cw: 该供应商的累计增加应付款（SUM所有记录的cw原始值）
        // - pia: 该供应商的累计增加预付款（SUM所有记录的pia原始值）
        // - balance: 该供应商的最后一条记录的应付款余额（取rn=1的记录，即最后时间的一条数据）
        // - 其他字段置空：category='', frame='', time='', number='', data=''
        // 按供应商分组聚合：每个供应商只输出一条记录
        // - SUM(cw): 累计该供应商所有记录的cw原始值
        // - SUM(pia): 累计该供应商所有记录的pia原始值
        // - MAX(CASE WHEN rn = 1 THEN balance END): 取最后一条记录（rn=1）的余额（已滚动累计）
        << "SELECT customer_name,\n"
        << "       '' AS category,\n"
        << "       '' AS frame,\n"
        << "       '' AS time,\n"
        << "       '' AS number,\n"
        << "       SUM(cw) AS cw,\n"
        << "       SUM(pia) AS pia,\n"
        << "       MAX(CASE WHEN rn = 1 THEN balance END) AS balance,\n"
        << "       '' AS data\n"
        << "FROM all_detail_with_balance\n"
        << "GROUP BY customer_name\n";

    // 欠款筛选：仅当 type=1 时保留余额>0（使用HAVING因为是在GROUP BY之后）
    if (query->type && query->type.getValue(0) == 1) {
        sql << "HAVING balance > 0\n";
    }

    // 排序：按供应商名称排序
    sql << "ORDER BY customer_name\n";

    // 分页 LIMIT offset, count 表示从第offset+1条开始，返回count条数据
    // 例如：LIMIT 10, 10 表示从第11条开始，返回10条数据 做到只返回第pageIndex页的数据
    if (pageSize > 0) {
        sql << "LIMIT " << std::to_string(((pageIndex - 1) * pageSize)) << "," << std::to_string(pageSize);
    }
    
    //根据 SqlSession 的实现，executeQuery 的执行流程：
//准备 SQL：使用 prepareStatement(sql) 创建预处理语句
//绑定参数：将 params 中的值绑定到 SQL 的 ? 占位符
//执行查询：调用 executeQuery() 执行 SQL
//遍历结果：循环调用 res->next() 获取每一行
//映射对象：对每一行调用 mapper.mapper(res) 转换为 DO 对象
//返回列表：返回 std::list<AccountPayableAgingReportViewDOPtr>
    return sqlSession->executeQuery<AccountPayableAgingReportViewDOPtr>(sql.str(), AccountPayableAgingReportWrapperPtr(), params);
}