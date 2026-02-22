#include "ProcurementDetailReportDAO.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include "ProcurementDetailReportMapper.h"


uint64_t ProcurementDetailReportDAO::count(const ProcurementDetailReportQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql =
		"SELECT COUNT(DISTINCT bor.id) "
		"FROM bor "
		"LEFT JOIN bor_info ON bor_info.pid = bor.id ";

	sql += queryConditionBuilder(query, params);

	std::cout << "[DEBUG] count SQL:\n" << sql << std::endl;
	std::cout << "[DEBUG] SqlParams (safe dump): total = " << params.size() << std::endl;

	uint64_t result = 0;
	try {
		result = sqlSession->executeQueryNumerical(sql, params);
	}
	catch (const std::exception& ex) {
		std::cerr << "[ERROR] executeQueryNumerical threw: " << ex.what() << std::endl;
	}
	catch (...) {
		std::cerr << "[ERROR] executeQueryNumerical threw unknown exception" << std::endl;
	}
	return result;
}




std::string ProcurementDetailReportDAO::queryConditionBuilder(const ProcurementDetailReportQuery::Wrapper& query, SqlParams& params)
{
	std::stringstream sqlCondition;
	sqlCondition << " WHERE 1=1";

	if (query->customer) {
		sqlCondition << " AND bor.supplier = ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue(""));
	}
	if (query->goods) {
		sqlCondition << " AND bor_info.goods = ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->goods.getValue(""));
	}
	if (query->number) {
		sqlCondition << " AND bor.number LIKE ?";
		std::string numLike = "%" + query->number.getValue("") + "%";
		SQLPARAMS_PUSH(params, "s", std::string, numLike);
	}
	if (query->warehouse) {
		sqlCondition << " AND bor_info.warehouse = ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->warehouse.getValue(""));
	}

	if (query->startDate) {
		sqlCondition << " AND bor.time >= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->startDate.getValue(""));
	}
	if (query->endDate) {
		sqlCondition << " AND bor.time <= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->endDate.getValue(""));
	}

	if (query->billType) {
		sqlCondition << " AND bor.source = ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->billType.getValue(""));
	}
	if (query->datas) {
		sqlCondition << " AND bor.data LIKE ?";
		std::string dataLike = "%" + query->datas.getValue("") + "%";
		SQLPARAMS_PUSH(params, "s", std::string, dataLike);
	}

	return sqlCondition.str();
}



// -----------------------------
// selectWithPage：
std::list<ProcurementDetailReportViewDOPtr>
ProcurementDetailReportDAO::selectWithPage(const ProcurementDetailReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
{

	SqlParams params;
	// 构建 SQL 语句
	std::string sql =
		"SELECT "
		" bor.id AS id, bor.source AS source, bor.frame AS frame, bor.supplier AS supplier, "
		" DATE_FORMAT(bor.time, '%Y-%m-%d') AS time, bor.number AS number, "
		" bor_info.goods AS goods, bor_info.attr AS attr, bor_info.unit AS unit, bor_info.warehouse AS warehouse, "
		" bor_info.price AS price, bor_info.nums AS nums, bor_info.dsc AS dsc, bor_info.total AS total, bor_info.tat AS tat, bor_info.tpt AS tpt, bor_info.data AS data "
		"FROM bor "
		"JOIN bor_info ON bor_info.pid = bor.id ";

	// 构建查询条件
	sql += queryConditionBuilder(query, params);
	// 构建排序语句
	sql += " ORDER BY bor.time DESC, bor.id DESC ";
	// 构建分页语句
	sql += " LIMIT " + std::to_string(((query->pageIndex - 1) * query->pageSize)) + "," + std::to_string(query->pageSize);

	return sqlSession->executeQuery<ProcurementDetailReportViewDOPtr>(sql, ProcurementDetailReportWrapperPtr(), params);
}

