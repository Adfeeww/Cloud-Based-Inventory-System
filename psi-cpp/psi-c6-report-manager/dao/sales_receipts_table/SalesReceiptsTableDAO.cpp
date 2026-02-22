#include "stdafx.h"
#include "SalesReceiptsTableDAO.h"
#include "SalesReceiptsTableMapper.h"


std::string SalesReceiptsTableDAO::getSelectClause()
{
	return
		"SELECT  "
		"      CASE  "
		u8"          WHEN bill.type = 'sell' THEN '销售单' "
		u8"          WHEN bill.type = 'sre' THEN '销售退货单' "
		//u8"          WHEN m.source_type = 'sell' THEN '销售单' "
		//u8"          WHEN m.source_type = 'sre' THEN '销售退货单' "
		u8"      END AS 单据类型, "
		u8"      f.name AS 所属组织, "
		u8"      c.name AS 客户, "
		u8"      DATE(m.time) AS 单据时间, "
		u8"      m.number AS 单据编号, "
		u8"      m.total AS 单据金额, "
		u8"      m.actual AS 实际金额, "
		u8"      m.money AS 单据收款, "
		u8"      (m.actual - m.money) AS 应收款余额, "
		"      CASE  "
		"          WHEN m.actual = 0 THEN 0 "
		"          ELSE ROUND((m.money / m.actual) * 100, 2) "
		u8"      END AS 收款率, "
		"      CASE m.nucleus "
		u8"          WHEN 0 THEN '未核销' "
		u8"          WHEN 1 THEN '部分核销' "
		u8"          WHEN 2 THEN '已核销' "
		u8"      END AS 核销状态, "
		u8"      m.data AS 备注信息 ";
}

std::string SalesReceiptsTableDAO::getFromClause()
{
	return
		"FROM ( "
		"      SELECT  "
		"          'sell' as source_type, id, frame, customer, time, number, total, actual, money, data, nucleus "
		"      FROM sell "
		"      WHERE examine = 1 "
		"      UNION ALL "
		"      SELECT  "
		"          'sre' as source_type, id, frame, customer, time, number, total, actual, money, data, nucleus "
		"      FROM sre "
		"      WHERE examine = 1 "
		"  ) AS m ";
}

std::string SalesReceiptsTableDAO::getJoinClause()
{
	return
		"  LEFT JOIN frame f ON m.frame = f.id "
		"  LEFT JOIN customer c ON m.customer = c.id "
		"  LEFT JOIN ( "
		"      SELECT pid, type FROM sell_bill WHERE type IN ('sell', 'sre') "
		"      UNION ALL "
		"      SELECT pid, type FROM sre_bill WHERE type IN ('sell', 'sre') "
		") AS bill ON m.id = bill.pid ";
}

// 查询条件构建器，根据Query对象动态构建查询条件相关参数
std::string SalesReceiptsTableDAO::queryConditionBuilder(const SalesReceiptsTableQuery::Wrapper& query, SqlParams& params)
{
	stringstream sqlCondition;
	sqlCondition << " WHERE 1=1 ";
	if (query->customer) {
		sqlCondition << " AND m.customer=? ";  //客户ID精确匹配
		SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue(""));
	}
	if (query->number) {
		sqlCondition << " AND m.number LIKE CONCAT('%',?,'%') ";  //单据编号模糊搜索
		SQLPARAMS_PUSH(params, "s", std::string, query->number.getValue(""));
	}
	if (query->startTime) { 
		sqlCondition << " AND m.time >= ? ";  //时间范围筛选
		SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
	}
	if (query->endTime) {
		sqlCondition << " AND m.time <= ? ";
		SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
	}
	if (query->nucleus) {  
		sqlCondition << " AND m.nucleus = ? ";  //核销状态
		SQLPARAMS_PUSH(params, "i", int, query->nucleus.getValue(0));
	}
	if (query->type) {
		sqlCondition << " AND bill.type = ? ";  //单据类型
		SQLPARAMS_PUSH(params, "s", string, query->type.getValue(""));
	}
	return sqlCondition.str();
}

std::string SalesReceiptsTableDAO::getOrderClause()
{
	return
		" ORDER BY m.time DESC, m.number DESC ";
}

uint64_t SalesReceiptsTableDAO::count(const SalesReceiptsTableQuery::Wrapper& query)
{
	SqlParams params;
	string sql = "SELECT COUNT(*) ";
	sql += getFromClause();
	sql += getJoinClause();
	sql += queryConditionBuilder(query, params);
	//std::cout << sql << std::endl;
	// 执行查询
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<SalesReceiptsTableDO> SalesReceiptsTableDAO::selectWithPage(const SalesReceiptsTableQuery::Wrapper& query)
{
	SqlParams params;
	string sql = getSelectClause();
	sql += getFromClause();
	sql += getJoinClause();
	sql += queryConditionBuilder(query, params);
	sql += getOrderClause();
	sql += " LIMIT " + std::to_string(((query->pageIndex - 1) * query->pageSize)) + "," + std::to_string(query->pageSize);
	//std::cout << sql << std::endl;

	// 执行查询
	return sqlSession->executeQuery<SalesReceiptsTableDO>(sql, SalesReceiptsTableMapper(), params);
}

//std::list<SalesReceiptsTableDO> SalesReceiptsTableDAO::selectAll(const SalesReceiptsTableQuery::Wrapper& query)
//{
//	SqlParams params;
//	string sql = getSelectClause();
//	sql += getFromClause();
//	sql += getJoinClause();
//	sql += queryConditionBuilder(query, params);
//	sql += getOrderClause();
//
//	// 执行查询
//	return sqlSession->executeQuery<SalesReceiptsTableDO>(sql, SalesReceiptsTableMapper(), params);
//}
