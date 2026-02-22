#include "SalesRankingReportDAO.h"
#include "stdafx.h"
#include "SalesRankingReportMapper.h"
/*
@author: WEI伦
@date: 2025/10/26
*/

std::list<PtrSalesRankingReportViewDO> SalesRankingReportDAO::selectWithPage(const SalesRankingTableQuery::Wrapper& query) {
	// 构建基础SQL
	stringstream sql;
	sql << R"(
		SELECT
			goods.name,
			goods.number,
			goods.spec,
			sor_info.attr,
			sor_info.unit,
			sor_info.nums,
			sor_info.dsc,
			sor_info.tat,
			sor_info.tpt,
			goods.buy AS buy_price,
			sor.time
		FROM goods
		INNER JOIN sor_info ON goods.id = sor_info.goods
		INNER JOIN sor ON sor_info.pid = sor.id
	)";

	// 构建查询条件
	SqlParams params;
	string whereClause = queryConditionBuilder(query, params);
	sql << whereClause;

	// 添加分页
	if (query->pageIndex && query->pageSize) {
		int pageIndex = query->pageIndex.getValue(1);
		int pageSize = query->pageSize.getValue(20);
		int offset = (pageIndex - 1) * pageSize;

		sql << " LIMIT ?, ?";
		SQLPARAMS_PUSH(params, "i", int, offset);
		SQLPARAMS_PUSH(params, "i", int, pageSize);
	}
	cout << "sql查询语句:" + sql.str() << endl;
	// 执行查询
	return sqlSession->executeQuery<PtrSalesRankingReportViewDO>(sql.str(), SalesRankingReportMapper(), params);
}

std::string SalesRankingReportDAO::queryConditionBuilder(const SalesRankingTableQuery::Wrapper& query, SqlParams& params) {
	stringstream sqlCondition;
	sqlCondition << " WHERE sor_info.nums > 0";

	// 商品名称条件（模糊查询）
	if (query->name && !query->name.getValue("").empty()) {
		sqlCondition << " AND goods.name LIKE ?";
		std::string nameParam = "%" + query->name.getValue("") + "%";
		SQLPARAMS_PUSH(params, "s", std::string, nameParam);
	}

	// 商品编号条件（精确匹配）
	if (query->number && !query->number.getValue("").empty()) {
		sqlCondition << " AND goods.number = ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->number.getValue(""));
	}

	// 起始时间条件
	if (query->startTime && !query->startTime.getValue("").empty()) {
		sqlCondition << " AND sor.time >= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
	}

	// 截至时间条件
	if (query->endTime && !query->endTime.getValue("").empty()) {
		sqlCondition << " AND sor.time <= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
	}

	return sqlCondition.str();
}

uint64_t SalesRankingReportDAO::getCount(const SalesRankingTableQuery::Wrapper& query)
{
	SqlParams params;
	string sql = "SELECT COUNT(*) FROM goods INNER JOIN sor_info ON goods.id = sor_info.goods INNER JOIN sor ON sor_info.pid = sor.id";
	// 构建查询条件
	sql += queryConditionBuilder(query, params);
	cout << "sql查询语句:" + sql << endl;
	// 执行查询
	return sqlSession->executeQueryNumerical(sql, params);
}




