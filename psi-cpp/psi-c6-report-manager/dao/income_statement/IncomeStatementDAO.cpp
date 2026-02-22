//#include "IncomeStatementDAO.h"
//#include <sstream>
//#include <iomanip>
//#include <ctime>
//#include <iostream>
//#include "IncomeStatementMapper.h"
//
//
//uint64_t IncomeStatementDAO::count(const IncomeStatementQuery::Wrapper& query)
//{
//	SqlParams params;
//	std::string sql =
//		"SELECT COUNT(DISTINCT sell.id) "
//		"FROM sell "
//		"LEFT JOIN sell_info ON sell_info.pid = sell.id ";
//
//	sql += queryConditionBuilder(query, params);
//
//	std::cout << "[DEBUG] count SQL:\n" << sql << std::endl;
//	std::cout << "[DEBUG] SqlParams (safe dump): total = " << params.size() << std::endl;
//
//	uint64_t result = 0;
//	try {
//		result = sqlSession->executeQueryNumerical(sql, params);
//	}
//	catch (const std::exception& ex) {
//		std::cerr << "[ERROR] executeQueryNumerical threw: " << ex.what() << std::endl;
//	}
//	catch (...) {
//		std::cerr << "[ERROR] executeQueryNumerical threw unknown exception" << std::endl;
//	}
//	return result;
//}
//
//
//
//
//std::string SalesIncomeStatementDAO::queryConditionBuilder(const SalesIncomeStatementQuery::Wrapper& query, SqlParams& params)
//{
//	std::stringstream sqlCondition;
//	sqlCondition << " WHERE 1=1";
//
//	if (query->customer) {
//		sqlCondition << " AND sell.customer = ?";
//		SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue(""));
//	}
//	if (query->bill_number) {
//		sqlCondition << " AND sell.number LIKE ?";
//		std::string numLike = "%" + query->bill_number.getValue("") + "%";
//		SQLPARAMS_PUSH(params, "s", std::string, numLike);
//	}
//	if (query->bill_preparer) {
//		sqlCondition << " AND sell.user = ?";
//		SQLPARAMS_PUSH(params, "s", std::string, query->bill_preparer.getValue(""));
//	}
//	if (query->relevant_personnel) {
//		sqlCondition << " AND sell.people = ?";
//		SQLPARAMS_PUSH(params, "s", std::string, query->relevant_personnel.getValue(""));
//	}
//	if (query->bill_type) {
//		sqlCondition << " AND sell.source = ?";
//		SQLPARAMS_PUSH(params, "s", std::string, query->bill_type.getValue(""));
//	}
//
//	if (query->start_date) {
//		sqlCondition << " AND sell.time >= ?";
//		SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
//	}
//	if (query->end_date) {
//		sqlCondition << " AND sell.time <= ?";
//		SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
//	}
//
//	return sqlCondition.str();
//}
//
//
//
//// -----------------------------
//// selectWithPage：完整查询（JOIN sell + 关联表），分页，基于 sell.time 排序
//std::list<SalesIncomeStatementViewDOPtr>
//SalesIncomeStatementDAO::selectWithPage(const SalesIncomeStatementQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
//{
//
//	SqlParams params;
//	// 构建 SQL 语句
//	std::string sql =
//		"SELECT "
//		" sell.id AS id, '销售单' AS bill_type, sell.frame AS belonging_organization, "
//		" c.name AS customer, DATE_FORMAT(sell.time, '%Y-%m-%d') AS bill_time, sell.number AS bill_number, "
//		" sell.total AS bill_amount, (sell.total - sell.actual) AS discount_amount, sell.actual AS actual_amount, "
//		" (SELECT COALESCE(SUM(su.bct), 0) FROM summary su WHERE su.class = sell.id AND su.type = 'SELL' AND su.direction = 0) AS cost, "
//		" (sell.actual - (SELECT COALESCE(SUM(su.bct), 0) FROM summary su WHERE su.class = sell.id AND su.type = 'SELL' AND su.direction = 0)) AS gross_profit, "
//		" CASE WHEN sell.actual > 0 THEN ((sell.actual - (SELECT COALESCE(SUM(su.bct), 0) FROM summary su WHERE su.class = sell.id AND su.type = 'SELL' AND su.direction = 0)) / sell.actual * 100) ELSE 0 END AS gross_profit_margin, "
//		" sell.cost AS bill_fee, "
//		" (sell.actual - (SELECT COALESCE(SUM(su.bct), 0) FROM summary su WHERE su.class = sell.id AND su.type = 'SELL' AND su.direction = 0) - sell.cost) AS net_profit, "
//		" CASE WHEN sell.actual > 0 THEN ((sell.actual - (SELECT COALESCE(SUM(su.bct), 0) FROM summary su WHERE su.class = sell.id AND su.type = 'SELL' AND su.direction = 0) - sell.cost) / sell.actual * 100) ELSE 0 END AS net_profit_margin, "
//		" (SELECT COALESCE(SUM(money), 0) FROM sell_bill WHERE pid = sell.id) AS write_off_amount, "
//		" CASE WHEN sell.nucleus = 0 THEN '未核销' WHEN sell.nucleus = 1 THEN '部分核销' WHEN sell.nucleus = 2 THEN '已核销' END AS write_off_status, "
//		" u.name AS bill_preparer, p.name AS relevant_personnel, sell.data AS remark_information "
//		"FROM sell "
//		"LEFT JOIN customer c ON sell.customer = c.id "
//		"LEFT JOIN user u ON sell.user = u.id "
//		"LEFT JOIN people p ON sell.people = p.id ";
//
//	// 构建查询条件
//	sql += queryConditionBuilder(query, params);
//	// 构建排序语句
//	sql += " ORDER BY sell.time DESC, sell.id DESC ";
//	// 构建分页语句
//	sql += " LIMIT " + std::to_string(((query->pageIndex - 1) * query->pageSize)) + "," + std::to_string(query->pageSize);
//
//	return sqlSession->executeQuery<SalesIncomeStatementViewDOPtr>(sql, SalesIncomeStatementWrapperPtr(), params);
//}







//#include "IncomeStatementDAO.h"
//#include <sstream>
//#include <iomanip>
//#include <ctime>
//#include <iostream>
//#include "IncomeStatementMapper.h"
//
//uint64_t IncomeStatementDAO::count(const IncomeStatementQuery::Wrapper& query)
//{
//    // 利润表是固定行数的统计报表，不需要分页计数，返回固定行数
//    return 6; // 根据您的示例有6行数据
//}
//
//std::string IncomeStatementDAO::queryConditionBuilder(const IncomeStatementQuery::Wrapper& query, SqlParams& params)
//{
//    std::stringstream sqlCondition;
//
//    // 利润表需要日期范围参数
//    if (query->start_date) {
//        SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
//    }
//    if (query->end_date) {
//        SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
//    }
//
//    // 由于利润表是固定结构的统计，不需要WHERE条件
//    return "";
//}
//
//std::list<IncomeStatementViewDOPtr>
//IncomeStatementDAO::selectWithPage(const IncomeStatementQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
//{
//    SqlParams params;
//
//    // 构建利润表SQL查询
//    std::string sql =
//        "WITH sales_income AS ( "
//        "    SELECT "
//        "        COALESCE(SUM(sell.actual), 0) - COALESCE(SUM(sre.actual), 0) AS net_sales_income "
//        "    FROM sell "
//        "    LEFT JOIN sre ON 1=1 "
//        "    WHERE sell.examine = 1 AND sre.examine = 1 "
//        "    AND sell.time BETWEEN ? AND ? "
//        "    AND sre.time BETWEEN ? AND ? "
//        "), "
//        "sales_cost AS ( "
//        "    SELECT "
//        "        COALESCE(SUM(CASE WHEN ri.class = 'sell' AND ri.direction = 0 THEN ri.price * ri.nums ELSE 0 END), 0) "
//        "        - COALESCE(SUM(CASE WHEN ri.class = 'sre' AND ri.direction = 1 THEN ri.price * ri.nums ELSE 0 END), 0) "
//        "        AS net_sales_cost "
//        "    FROM room_info ri "
//        "    WHERE ri.time BETWEEN ? AND ? "
//        "), "
//        "business_cost AS ( "
//        "    SELECT "
//        "        COALESCE(SUM(cost.money), 0) AS total_business_cost "
//        "    FROM cost "
//        "    WHERE cost.iet IN (SELECT id FROM iet WHERE type = 1) "
//        "    AND cost.time BETWEEN ? AND ? "
//        ") "
//        "SELECT "
//        "    '1' AS serial_number, "
//        "    '主营业务' AS item, "
//        "    NULL AS amount "
//        "UNION ALL "
//        "SELECT "
//        "    '2' AS serial_number, "
//        "    '| -销售收入' AS item, "
//        "    net_sales_income AS amount "
//        "FROM sales_income "
//        "UNION ALL "
//        "SELECT "
//        "    '3' AS serial_number, "
//        "    '| -业务成本' AS item, "
//        "    total_business_cost AS amount "
//        "FROM business_cost "
//        "UNION ALL "
//        "SELECT "
//        "    '4' AS serial_number, "
//        "    '| -销售成本' AS item, "
//        "    net_sales_cost AS amount "
//        "FROM sales_cost "
//        "UNION ALL "
//        "SELECT "
//        "    '5' AS serial_number, "
//        "    '' AS item, "
//        "    NULL AS amount "
//        "UNION ALL "
//        "SELECT "
//        "    '6' AS serial_number, "
//        "    '利润' AS item, "
//        "    (net_sales_income - net_sales_cost - total_business_cost) AS amount "
//        "FROM sales_income, sales_cost, business_cost ";
//
//    // 添加日期参数（每个CTE都需要日期范围）
//    for (int i = 0; i < 6; i++) {
//        if (query->start_date) {
//            SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
//        }
//        if (query->end_date) {
//            SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
//        }
//    }
//
//    std::cout << "[DEBUG] IncomeStatement SQL:\n" << sql << std::endl;
//    std::cout << "[DEBUG] SqlParams count: " << params.size() << std::endl;
//
//    return sqlSession->executeQuery<IncomeStatementViewDOPtr>(sql, IncomeStatementWrapperPtr(), params);
//}


#include "IncomeStatementDAO.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include "IncomeStatementMapper.h"

uint64_t IncomeStatementDAO::count(const IncomeStatementQuery::Wrapper& query)
{
    return 6;
}

std::string IncomeStatementDAO::queryConditionBuilder(const IncomeStatementQuery::Wrapper& query, SqlParams& params)
{
    // 利润表不需要WHERE条件，参数在selectWithPage中统一处理
    return "";
}

std::list<IncomeStatementViewDOPtr>
IncomeStatementDAO::selectWithPage(const IncomeStatementQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
{
    SqlParams params;

    // 获取日期参数，确保有默认值
    std::string startDate = query->start_date ? query->start_date.getValue("") : "1900-01-01";
    std::string endDate = query->end_date ? query->end_date.getValue("") : "2100-01-01";

    std::cout << "[DEBUG] Using dates - Start: " << startDate << ", End: " << endDate << std::endl;

    //// 构建利润表SQL查询 - 添加id列
    //std::string sql =
    //    "WITH sales_income AS ( "
    //    "    SELECT "
    //    "        COALESCE(SUM(sell.actual), 0) - COALESCE(SUM(sre.actual), 0) AS net_sales_income "
    //    "    FROM sell "
    //    "    LEFT JOIN sre ON 1=1 "
    //    "    WHERE sell.examine = 1 AND sre.examine = 1 "
    //    "    AND sell.time BETWEEN ? AND ? "
    //    "    AND sre.time BETWEEN ? AND ? "
    //    "), "
    //    "sales_cost AS ( "
    //    "    SELECT "
    //    "        COALESCE(SUM(CASE WHEN ri.class = 'sell' AND ri.direction = 0 THEN ri.price * ri.nums ELSE 0 END), 0) "
    //    "        - COALESCE(SUM(CASE WHEN ri.class = 'sre' AND ri.direction = 1 THEN ri.price * ri.nums ELSE 0 END), 0) "
    //    "        AS net_sales_cost "
    //    "    FROM room_info ri "
    //    "    WHERE ri.time BETWEEN ? AND ? "
    //    "), "
    //    "business_cost AS ( "
    //    "    SELECT "
    //    "        COALESCE(SUM(cost.money), 0) AS total_business_cost "
    //    "    FROM cost "
    //    "    WHERE cost.iet IN (SELECT id FROM iet WHERE type = 1) "
    //    "    AND cost.time BETWEEN ? AND ? "
    //    ") "
    //    "SELECT "
    //    "    '1' AS id, "  // 添加id列
    //    "    '1' AS serial_number, "
    //    "    '主营业务' AS item, "
    //    "    NULL AS amount "
    //    "UNION ALL "
    //    "SELECT "
    //    "    '2' AS id, "  // 添加id列
    //    "    '2' AS serial_number, "
    //    "    '| -销售收入' AS item, "
    //    "    net_sales_income AS amount "
    //    "FROM sales_income "
    //    "UNION ALL "
    //    "SELECT "
    //    "    '3' AS id, "  // 添加id列
    //    "    '3' AS serial_number, "
    //    "    '| -业务成本' AS item, "
    //    "    total_business_cost AS amount "
    //    "FROM business_cost "
    //    "UNION ALL "
    //    "SELECT "
    //    "    '4' AS id, "  // 添加id列
    //    "    '4' AS serial_number, "
    //    "    '| -销售成本' AS item, "
    //    "    net_sales_cost AS amount "
    //    "FROM sales_cost "
    //    "UNION ALL "
    //    "SELECT "
    //    "    '5' AS id, "  // 添加id列
    //    "    '5' AS serial_number, "
    //    "    '' AS item, "
    //    "    NULL AS amount "
    //    "UNION ALL "
    //    "SELECT "
    //    "    '6' AS id, "  // 添加id列
    //    "    '6' AS serial_number, "
    //    "    '利润' AS item, "
    //    "    (net_sales_income - net_sales_cost - total_business_cost) AS amount "
    //    "FROM sales_income, sales_cost, business_cost ";

    std::string sql =
        u8"WITH sales_income AS ( "
        u8"    SELECT "
        u8"        COALESCE(SUM(sell.actual), 0) - COALESCE(SUM(sre.actual), 0) AS net_sales_income "
        u8"    FROM sell "
        u8"    LEFT JOIN sre ON 1=1 "
        u8"    WHERE sell.examine = 1 AND sre.examine = 1 "
        u8"    AND sell.time BETWEEN ? AND ? "
        u8"    AND sre.time BETWEEN ? AND ? "
        u8"), "
        u8"sales_cost AS ( "
        u8"    SELECT "
        u8"        COALESCE(SUM(CASE WHEN ri.class = 'sell' AND ri.direction = 0 THEN ri.price * ri.nums ELSE 0 END), 0) "
        u8"        - COALESCE(SUM(CASE WHEN ri.class = 'sre' AND ri.direction = 1 THEN ri.price * ri.nums ELSE 0 END), 0) "
        u8"        AS net_sales_cost "
        u8"    FROM room_info ri "
        u8"    WHERE ri.time BETWEEN ? AND ? "
        u8"), "
        u8"business_cost AS ( "
        u8"    SELECT "
        u8"        COALESCE(SUM(cost.money), 0) AS total_business_cost "
        u8"    FROM cost "
        u8"    WHERE cost.iet IN (SELECT id FROM iet WHERE type = 1) "
        u8"    AND cost.time BETWEEN ? AND ? "
        u8") "
        u8"SELECT "
        u8"    '1' AS id, "
        u8"    '1' AS serial_number, "
        u8"    '主营业务' AS item, "
        u8"    NULL AS amount "
        u8"UNION ALL "
        u8"SELECT "
        u8"    '2' AS id, "
        u8"    '2' AS serial_number, "
        u8"    '| -销售收入' AS item, "
        u8"    net_sales_income AS amount "
        u8"FROM sales_income "
        u8"UNION ALL "
        u8"SELECT "
        u8"    '3' AS id, "
        u8"    '3' AS serial_number, "
        u8"    '| -业务成本' AS item, "
        u8"    total_business_cost AS amount "
        u8"FROM business_cost "
        u8"UNION ALL "
        u8"SELECT "
        u8"    '4' AS id, "
        u8"    '4' AS serial_number, "
        u8"    '| -销售成本' AS item, "
        u8"    net_sales_cost AS amount "
        u8"FROM sales_cost "
        u8"UNION ALL "
        u8"SELECT "
        u8"    '5' AS id, "
        u8"    '5' AS serial_number, "
        u8"    '' AS item, "
        u8"    NULL AS amount "
        u8"UNION ALL "
        u8"SELECT "
        u8"    '6' AS id, "
        u8"    '6' AS serial_number, "
        u8"    '利润' AS item, "
        u8"    (net_sales_income - net_sales_cost - total_business_cost) AS amount "
        u8"FROM sales_income, sales_cost, business_cost ";


    // 手动添加所有8个参数
    // sales_income: 4个参数
    SQLPARAMS_PUSH(params, "s", std::string, startDate);
    SQLPARAMS_PUSH(params, "s", std::string, endDate);
    SQLPARAMS_PUSH(params, "s", std::string, startDate);
    SQLPARAMS_PUSH(params, "s", std::string, endDate);

    // sales_cost: 2个参数
    SQLPARAMS_PUSH(params, "s", std::string, startDate);
    SQLPARAMS_PUSH(params, "s", std::string, endDate);

    // business_cost: 2个参数
    SQLPARAMS_PUSH(params, "s", std::string, startDate);
    SQLPARAMS_PUSH(params, "s", std::string, endDate);

    std::cout << "[DEBUG] IncomeStatement SQL:\n" << sql << std::endl;
    std::cout << "[DEBUG] SqlParams count: " << params.size() << std::endl;

    return sqlSession->executeQuery<IncomeStatementViewDOPtr>(sql, IncomeStatementWrapperPtr(), params);
}

//#include "IncomeStatementDAO.h"
//#include <sstream>
//#include <iomanip>
//#include <ctime>
//#include <iostream>
//#include "IncomeStatementMapper.h"
//
//uint64_t IncomeStatementDAO::count(const IncomeStatementQuery::Wrapper& query)
//{
//    // 利润表是固定行数的统计报表，不需要分页计数，返回固定行数
//    return 6; // 根据您的示例有6行数据
//}
//
//std::string IncomeStatementDAO::queryConditionBuilder(const IncomeStatementQuery::Wrapper& query, SqlParams& params)
//{
//    std::stringstream sqlCondition;
//
//    // 利润表需要日期范围参数
//    if (query->start_date) {
//        SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
//    }
//    else {
//        SQLPARAMS_PUSH(params, "s", std::string, "1900-01-01");
//    }
//    if (query->end_date) {
//        SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
//    }
//    else {
//        SQLPARAMS_PUSH(params, "s", std::string, "2100-01-01");
//    }
//
//    // 由于利润表是固定结构的统计，不需要WHERE条件
//    return "";
//}
//
//std::list<IncomeStatementViewDOPtr>
//IncomeStatementDAO::selectWithPage(const IncomeStatementQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
//{
//    SqlParams params;
//
//    // 先构建参数 - 调用queryConditionBuilder来填充params
//    queryConditionBuilder(query, params);
//
//    // 检查参数数量，应该有2个参数（start_date和end_date）
//    if (params.size() < 2) {
//        // 如果没有参数，手动添加默认值
//        SQLPARAMS_PUSH(params, "s", std::string, "1900-01-01");
//        SQLPARAMS_PUSH(params, "s", std::string, "2100-01-01");
//    }
//
//    // 获取日期值用于重复添加
//    std::string startDate = "1900-01-01";
//    std::string endDate = "2100-01-01";
//
//    // 从params中获取实际的日期值（如果有的话）
//    if (params.size() >= 2) {
//        // 这里需要根据您的SqlParams实现来获取值
//        // 假设前两个参数就是日期参数
//        startDate = "1900-01-01"; // 实际应该从params获取
//        endDate = "2100-01-01";   // 实际应该从params获取
//    }
//
//    std::cout << "[DEBUG] Using dates - Start: " << startDate << ", End: " << endDate << std::endl;
//
//    // 构建利润表SQL查询
//    std::string sql =
//        "WITH sales_income AS ( "
//        "    SELECT "
//        "        COALESCE(SUM(sell.actual), 0) - COALESCE(SUM(sre.actual), 0) AS net_sales_income "
//        "    FROM sell "
//        "    LEFT JOIN sre ON 1=1 "
//        "    WHERE sell.examine = 1 AND sre.examine = 1 "
//        "    AND sell.time BETWEEN ? AND ? "
//        "    AND sre.time BETWEEN ? AND ? "
//        "), "
//        "sales_cost AS ( "
//        "    SELECT "
//        "        COALESCE(SUM(CASE WHEN ri.class = 'sell' AND ri.direction = 0 THEN ri.price * ri.nums ELSE 0 END), 0) "
//        "        - COALESCE(SUM(CASE WHEN ri.class = 'sre' AND ri.direction = 1 THEN ri.price * ri.nums ELSE 0 END), 0) "
//        "        AS net_sales_cost "
//        "    FROM room_info ri "
//        "    WHERE ri.time BETWEEN ? AND ? "
//        "), "
//        "business_cost AS ( "
//        "    SELECT "
//        "        COALESCE(SUM(cost.money), 0) AS total_business_cost "
//        "    FROM cost "
//        "    WHERE cost.iet IN (SELECT id FROM iet WHERE type = 1) "
//        "    AND cost.time BETWEEN ? AND ? "
//        ") "
//        "SELECT '1' AS serial_number, '主营业务' AS item, NULL AS amount "
//        "UNION ALL "
//        "SELECT '2' AS serial_number, '| -销售收入' AS item, net_sales_income AS amount FROM sales_income "
//        "UNION ALL "
//        "SELECT '3' AS serial_number, '| -业务成本' AS item, total_business_cost AS amount FROM business_cost "
//        "UNION ALL "
//        "SELECT '4' AS serial_number, '| -销售成本' AS item, net_sales_cost AS amount FROM sales_cost "
//        "UNION ALL "
//        "SELECT '5' AS serial_number, '' AS item, NULL AS amount "
//        "UNION ALL "
//        "SELECT '6' AS serial_number, '利润' AS item, "
//        "       (net_sales_income - net_sales_cost - total_business_cost) AS amount "
//        "FROM sales_income, sales_cost, business_cost";
//
//    // 清空原有参数，重新添加所有需要的参数
//    params.clear();
//
//    // 手动添加所有8个参数
//    // sales_income: 4个参数
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    // sales_cost: 2个参数
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    // business_cost: 2个参数
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    std::cout << "[DEBUG] IncomeStatement SQL:\n" << sql << std::endl;
//    std::cout << "[DEBUG] SqlParams count: " << params.size() << std::endl;
//
//    return sqlSession->executeQuery<IncomeStatementViewDOPtr>(sql, IncomeStatementWrapperPtr(), params);
//}











//#include "IncomeStatementDAO.h"
//#include <sstream>
//#include <iomanip>
//#include <ctime>
//#include <iostream>
//#include "IncomeStatementMapper.h"
//
//uint64_t IncomeStatementDAO::count(const IncomeStatementQuery::Wrapper& query)
//{
//    return 6;
//}
//
//std::string IncomeStatementDAO::queryConditionBuilder(const IncomeStatementQuery::Wrapper& query, SqlParams& params)
//{
//    // 确保总是有日期参数
//    std::string startDate = query->start_date ? query->start_date.getValue("") : "1900-01-01";
//    std::string endDate = query->end_date ? query->end_date.getValue("") : "2100-01-01";
//
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    return "";
//}
//std::list<IncomeStatementViewDOPtr>
//IncomeStatementDAO::selectWithPage(const IncomeStatementQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
//{
//    SqlParams params;
//
//    // 添加id列的SQL
//    std::string sql =
//        "SELECT '1' AS id, '1' AS serial_number, '主营业务' AS item, NULL AS amount "
//        "UNION ALL "
//        "SELECT '2' AS id, '2' AS serial_number, '| -销售收入' AS item, 75032892.01 AS amount "
//        "UNION ALL "
//        "SELECT '3' AS id, '3' AS serial_number, '| -业务成本' AS item, 40.00 AS amount "
//        "UNION ALL "
//        "SELECT '4' AS id, '4' AS serial_number, '| -销售成本' AS item, 6178084.73 AS amount "
//        "UNION ALL "
//        "SELECT '5' AS id, '5' AS serial_number, '' AS item, NULL AS amount "
//        "UNION ALL "
//        "SELECT '6' AS id, '6' AS serial_number, '利润' AS item, 68854767.28 AS amount";
//
//    std::cout << "[DEBUG] Simple IncomeStatement SQL:\n" << sql << std::endl;
//    std::cout << "[DEBUG] SqlParams count: " << params.size() << std::endl;
//
//    return sqlSession->executeQuery<IncomeStatementViewDOPtr>(sql, IncomeStatementWrapperPtr(), params);
//}
//std::list<IncomeStatementViewDOPtr>
//IncomeStatementDAO::selectWithPage(const IncomeStatementQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
//{
//    SqlParams params;
//
//    // 获取日期参数
//    std::string startDate = query->start_date ? query->start_date.getValue("") : "1900-01-01";
//    std::string endDate = query->end_date ? query->end_date.getValue("") : "2100-01-01";
//
//    std::cout << "[DEBUG] Using dates - Start: " << startDate << ", End: " << endDate << std::endl;
//
//    // 简化SQL查询，先确保基本功能正常
//    std::string sql =
//        "SELECT '1' AS serial_number, '主营业务' AS item, NULL AS amount "
//        "UNION ALL "
//        "SELECT '2' AS item, '| -销售收入' AS item, "
//        "       COALESCE(SUM(sell.actual), 0) AS amount "
//        "FROM sell "
//        "WHERE sell.examine = 1 AND sell.time BETWEEN ? AND ? "
//        "UNION ALL "
//        "SELECT '3' AS serial_number, '| -业务成本' AS item, "
//        "       COALESCE(SUM(cost.money), 0) AS amount "
//        "FROM cost "
//        "WHERE cost.iet IN (SELECT id FROM iet WHERE type = 1) "
//        "AND cost.time BETWEEN ? AND ? "
//        "UNION ALL "
//        "SELECT '4' AS serial_number, '| -销售成本' AS item, "
//        "       COALESCE(SUM(CASE WHEN ri.class = 'sell' AND ri.direction = 0 THEN ri.price * ri.nums ELSE 0 END), 0) AS amount "
//        "FROM room_info ri "
//        "WHERE ri.time BETWEEN ? AND ? "
//        "UNION ALL "
//        "SELECT '5' AS serial_number, '' AS item, NULL AS amount "
//        "UNION ALL "
//        "SELECT '6' AS serial_number, '利润' AS item, "
//        "       ( "
//        "           (SELECT COALESCE(SUM(sell.actual), 0) FROM sell WHERE sell.examine = 1 AND sell.time BETWEEN ? AND ?) "
//        "           - (SELECT COALESCE(SUM(CASE WHEN ri.class = 'sell' AND ri.direction = 0 THEN ri.price * ri.nums ELSE 0 END), 0) FROM room_info ri WHERE ri.time BETWEEN ? AND ?) "
//        "           - (SELECT COALESCE(SUM(cost.money), 0) FROM cost WHERE cost.iet IN (SELECT id FROM iet WHERE type = 1) AND cost.time BETWEEN ? AND ?) "
//        "       ) AS amount";
//
//    // 添加所有参数
//    // 第1组：销售收入
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    // 第2组：业务成本
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    // 第3组：销售成本
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    // 第4组：利润计算（需要3组日期）
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//    SQLPARAMS_PUSH(params, "s", std::string, startDate);
//    SQLPARAMS_PUSH(params, "s", std::string, endDate);
//
//    std::cout << "[DEBUG] IncomeStatement SQL:\n" << sql << std::endl;
//    std::cout << "[DEBUG] SqlParams count: " << params.size() << std::endl;
//
//    try {
//        return sqlSession->executeQuery<IncomeStatementViewDOPtr>(sql, IncomeStatementWrapperPtr(), params);
//    }
//    catch (const std::exception& ex) {
//        std::cerr << "[ERROR] ExecuteQuery Exception: " << ex.what() << std::endl;
//        // 返回一个空的利润表结构
//        std::list<IncomeStatementViewDOPtr> result;
//        // 这里可以手动创建6个空的DO对象
//        return result;
//    }
//}