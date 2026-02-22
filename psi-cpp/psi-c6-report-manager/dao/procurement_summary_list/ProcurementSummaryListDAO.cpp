#include "stdafx.h"
#include "ProcurementSummaryListDAO.h"
#include "ProcurementSummaryListMapper.h"
#include <sstream>
#include <algorithm> 

using namespace std;

// 构建查询条件
string ProcurementSummaryListDAO::queryConditionBuilder(const ProcurementSummaryListQuery::Wrapper& query, SqlParams& params)
{
    stringstream sqlCondition;
    sqlCondition << " WHERE 1=1";

    // 1. 商品名称
    if (query->goods && !query->goods.getValue("").empty()) {
        sqlCondition << " AND g.`name` LIKE ?";
        SQLPARAMS_PUSH(params, "s", string, "%" + query->goods.getValue("") + "%");
    }

    // 2. 仓库
    if (query->warehouse && !query->warehouse.getValue("").empty()) {
        string warehouseNames = query->warehouse.getValue("");
        vector<string> names;
        stringstream ss(warehouseNames);
        string name;
        while (getline(ss, name, ',')) {
            if (!name.empty()) names.push_back(name);
        }
        if (!names.empty()) {
            sqlCondition << " AND w.`name` IN (";
            for (size_t i = 0; i < names.size(); ++i) {
                if (i > 0) sqlCondition << ", ";
                sqlCondition << "?";
                SQLPARAMS_PUSH(params, "s", string, names[i]);
            }
            sqlCondition << ")";
        }
    }

    // 3. 供应商
    if (query->supplier && !query->supplier.getValue("").empty()) {
        sqlCondition << " AND s.`name` = ?";
        SQLPARAMS_PUSH(params, "s", string, query->supplier.getValue(""));
    }

    // 4. 用户
    if (query->user && !query->user.getValue("").empty()) {
        sqlCondition << " AND u.`name` = ?";
        SQLPARAMS_PUSH(params, "s", string, query->user.getValue(""));
    }

    // 5. 关联人员
    if (query->people && !query->people.getValue("").empty()) {
        sqlCondition << " AND p.`name` = ?";
        SQLPARAMS_PUSH(params, "s", string, query->people.getValue(""));
    }

    // 6. 时间筛选
    if (query->startTime && !query->startTime.getValue("").empty()) {
        sqlCondition << " AND b.`time` >= ?";
        SQLPARAMS_PUSH(params, "s", string, query->startTime.getValue(""));
    }
    if (query->endTime && !query->endTime.getValue("").empty()) {
        sqlCondition << " AND b.`time` <= ?";
        SQLPARAMS_PUSH(params, "s", string, query->endTime.getValue(""));
    }

    return sqlCondition.str();
}

// 统计总条数（逻辑不变，确保关联表完整）
uint64_t ProcurementSummaryListDAO::count(const ProcurementSummaryListQuery::Wrapper& query)
{
    SqlParams params;
    stringstream sql;

    sql << "SELECT COUNT(DISTINCT bi.id) AS total "
        << "FROM buy_info bi "
        << "INNER JOIN buy b ON bi.pid = b.id "
        << "INNER JOIN goods g ON bi.goods = g.id "
        << "INNER JOIN warehouse w ON bi.warehouse = w.id "
        << "INNER JOIN supplier s ON b.supplier = s.id "
        << "INNER JOIN `user` u ON b.`user` = u.id "
        << "INNER JOIN people p ON b.people = p.id "
        << "LEFT JOIN bre_info bri ON bi.id = bri.source "
        << "LEFT JOIN bre br ON bri.pid = br.id AND br.source = b.id "
        << "LEFT JOIN attr at ON bi.attr = at.id "
        << queryConditionBuilder(query, params);

    return sqlSession->executeQueryNumerical(sql.str(), params);
}

// 分页查询
list<ProcurementSummaryListViewDO> ProcurementSummaryListDAO::selectWithPage(const ProcurementSummaryListQuery::Wrapper& query)
{
    SqlParams mainParams;
    SqlParams subParams;
    stringstream sql;
    string orderMethod = query->orderMethod ? query->orderMethod.getValue("") : "";

    string mainWhere = queryConditionBuilder(query, mainParams);
    string subWhere = queryConditionBuilder(query, subParams);

    sql << "SELECT "
        << "g.`name` AS goods, "                  // 1. 商品名称
        << "IFNULL(at.`name`, '') AS attr, "      // 2. 辅助属性
        << "w.`name` AS warehouse, "              // 3. 仓库名称
        << "bi.`unit` AS unit, "                  // 4. 单位
        << "bi.price AS buy_price, "              // 5. 采购单价
        << "bi.nums AS buy_nums, "                // 6. 采购数量
        << "bi.total AS buy_amount, "             // 7. 采购金额
        << "IFNULL(bri.price, 0) AS bre_price, "  // 8. 退货单价
        << "IFNULL(bri.nums, 0) AS bre_nums, "    // 9. 退货数量
        << "IFNULL(bri.total, 0) AS bre_amount, " // 10. 退货金额
        << "(bi.nums - IFNULL(bri.nums, 0)) AS total_nums, " // 11. 剩余数量
        << "(bi.total - IFNULL(bri.total, 0)) AS total_amount, " // 12. 剩余金额
        << "s.`name` AS supplier, "               // 13. 供应商名称（b.supplier关联s.id）
        << "u.`name` AS `user`, "                 // 14. 制单人名称（b.user关联u.id）
        << "p.`name` AS `people`, "               // 15. 关联人员名称（b.people关联p.id）
        << "total_stats.buy_total_amount, "       // 16. 采购总金额
        << "total_stats.bre_total_amount, "       // 17. 退货总金额
        << "total_stats.summary_amount "          // 18. 汇总金额
        << "FROM buy_info bi "
        << "INNER JOIN buy b ON bi.pid = b.id "
        << "INNER JOIN goods g ON bi.goods = g.id "
        << "INNER JOIN warehouse w ON bi.warehouse = w.id "
        << "INNER JOIN supplier s ON b.supplier = s.id "  // 供应商关联
        << "INNER JOIN `user` u ON b.`user` = u.id "      // 用户关联
        << "INNER JOIN people p ON b.people = p.id "      // 人员关联
        << "LEFT JOIN bre_info bri ON bi.id = bri.source "
        << "LEFT JOIN bre br ON bri.pid = br.id AND br.source = b.id "
        << "LEFT JOIN attr at ON bi.attr = at.id "
        << "CROSS JOIN ( "
        << "SELECT "
        << "SUM(bi.total) AS buy_total_amount, "
        << "SUM(IFNULL(bri.total, 0)) AS bre_total_amount, "
        << "SUM(bi.total - IFNULL(bri.total, 0)) AS summary_amount "
        << "FROM buy_info bi "
        << "INNER JOIN buy b ON bi.pid = b.id "
        << "INNER JOIN goods g ON bi.goods = g.id "
        << "INNER JOIN warehouse w ON bi.warehouse = w.id "
        << "INNER JOIN supplier s ON b.supplier = s.id "
        << "INNER JOIN `user` u ON b.`user` = u.id "
        << "INNER JOIN people p ON b.people = p.id "
        << "LEFT JOIN bre_info bri ON bi.id = bri.source "
        << "LEFT JOIN bre br ON bri.pid = br.id AND br.source = b.id "
        << "LEFT JOIN attr at ON bi.attr = at.id "
        << subWhere  // 子查询条件
        << ") AS total_stats "
        << mainWhere  // 主查询条件
        << " ORDER BY ";

    if (orderMethod == "按商品") { 
        sql << "g.`id` ASC, bi.attr ASC, w.`name` ASC "; 
    }
    else if (orderMethod == "按供应商") {
        sql << "s.`id` ASC, g.`name` ASC, bi.attr ASC, w.`name` ASC "; 
    }
    else if (orderMethod == "按用户") {
        sql << "u.`id` ASC, g.`name` ASC, bi.attr ASC, w.`name` ASC "; 
    }
    else if (orderMethod == "按人员") {
        sql << "p.`id` ASC, g.`name` ASC, bi.attr ASC, w.`name` ASC "; 
    }
    else {
        sql << "g.`name` ASC, bi.attr ASC, w.`name` ASC "; 
    }

    // 分页条件
    oatpp::data::mapping::type::UInt64 pageIndex = (query->pageIndex < 1) ? static_cast<oatpp::data::mapping::type::UInt64>(1) : query->pageIndex;
    oatpp::data::mapping::type::UInt64 pageSize = (query->pageSize < 1) ? static_cast<oatpp::data::mapping::type::UInt64>(10) : query->pageSize;
    int offset = (pageIndex - 1) * pageSize;
    sql << " LIMIT " << offset << "," << pageSize;

    // 合并参数
    mainParams.insert(mainParams.end(), subParams.begin(), subParams.end());

    // 执行查询并返回结果
    return sqlSession->executeQuery<ProcurementSummaryListViewDO>(
        sql.str(),
        ProcurementSummaryListMapper(),
        mainParams
    );
}