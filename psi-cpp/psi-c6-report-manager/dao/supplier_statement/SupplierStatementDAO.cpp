#include "stdafx.h"
#include "SupplierStatementDAO.h"
#include "SupplierStatementMapper.h"

std::string SupplierStatementDAO::getItemFromClause()
{
	return
		"FROM ( "
		"    SELECT "
		"        'buy' as type, "
		"        id, frame, supplier, time, number, "
		"        total, "
		"        (total - actual) as discount, "
		"        actual, "
		"        money, "
		"        data "
		"    FROM buy "
		"    WHERE examine = 1     "
		"    UNION ALL    "
		"    SELECT "
		"        'bre' as type, "
		"        id, frame, supplier, time, number, "
		"        -total as total, "
		"        -(total - actual) as discount, "
		"        -actual as actual, "
		"        -money as money, "
		"        data "
		"    FROM bre "
		"    WHERE examine = 1     "
		"    UNION ALL     "
		"    SELECT "
		"        'omy' as type, "
		"        id, frame, supplier, time, number, "
		"        total, "
		"        0 as discount, "
		"        0 as actual, "
		"        total as money, "
		"        data "
		"    FROM omy "
		"    WHERE examine = 1    "
		"    UNION ALL    "
		"    SELECT "
		"        'oce' as type, "
		"        id, frame, supplier, time, number, "
		"        total, "
		"        (total - actual) as discount, "
		"        actual, "
		"        money, "
		"        data "
		"    FROM oce "
		"    WHERE examine = 1 "
		") as m ";
}

std::string SupplierStatementDAO::queryCalcConditionBuilder(const SupplierStatementQuery::Wrapper& query, SqlParams& params)
{
	stringstream sqlCondition;
	sqlCondition << " WHERE examine = 1 ";
	sqlCondition << " AND supplier=? ";  // 必填项
	SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));

	if (query->startTime) {
		sqlCondition << " AND time < ? ";  
		SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
	}
	else //不设置起始时间 整个余额计算会重复*2
	{
		sqlCondition << " AND time < '1970-01-01' ";
	}
	return sqlCondition.str();
}

std::string SupplierStatementDAO::queryItemConditionBuilder(const SupplierStatementQuery::Wrapper& query, SqlParams& params)
{
	stringstream sqlCondition;
	sqlCondition << " WHERE 1=1 ";
	sqlCondition << " AND m.supplier=? ";
	SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));

	if (query->startTime) {
		sqlCondition << " AND m.time >= ? ";  
		SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
	}
	if (query->endTime) {
		sqlCondition << " AND m.time <= ? ";
		SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
	}
	return sqlCondition.str();
}

std::string SupplierStatementDAO::queryDetailConditionBuilder(std::string id, SqlParams& params)
{
	stringstream sqlCondition;
	sqlCondition << " WHERE info.pid=? ";
	SQLPARAMS_PUSH(params, "s", std::string, id);
	return sqlCondition.str();
}

uint64_t SupplierStatementDAO::count(const SupplierStatementQuery::Wrapper& query)
{
	SqlParams params;
	string sql = "SELECT COUNT(*) ";
	sql += getItemFromClause();
	sql += queryItemConditionBuilder(query, params);
	std::cout << sql<<std::endl;
	// 执行查询
	return sqlSession->executeQueryNumerical(sql, params);
}

SupplierStatementBalanceDO SupplierStatementDAO::balanceCalc(const SupplierStatementQuery::Wrapper& query)
{
	SqlParams params;
	string sql = u8"SELECT '期初余额' as bill_name,SUM(balance_change) as initial_balance "
		"FROM ( "
		"    SELECT COALESCE(SUM(actual - money), 0) as balance_change "
		"    FROM buy ";
	sql += queryCalcConditionBuilder(query, params);
	sql += "    UNION ALL "
		"    SELECT COALESCE(SUM(-(actual - money)), 0) as balance_change "
		"    FROM bre ";
	sql += queryCalcConditionBuilder(query, params);
	sql += "    UNION ALL "
		"    SELECT COALESCE(SUM(-total), 0) as balance_change "
		"    FROM omy ";
	sql += queryCalcConditionBuilder(query, params);
	sql += "    UNION ALL "
		"    SELECT COALESCE(SUM(actual - money), 0) as balance_change "
		"    FROM oce ";
	sql += queryCalcConditionBuilder(query, params);
	sql += ") as balance_calc; ";
	//std::cout << sql << std::endl;
	// 执行查询
	return sqlSession->executeQueryOne<SupplierStatementBalanceDO>(sql, SupplierStatementBalanceMapper(), params);
}

std::list<SupplierStatementItemDO> SupplierStatementDAO::selectItems(const SupplierStatementQuery::Wrapper& query)
{
	SqlParams params;
	string sql = "SELECT "
		"    m.id, "
		"    m.type, "
		"    CASE "
		u8"        WHEN m.type = 'buy' THEN '采购单' "
		u8"        WHEN m.type = 'bre' THEN '采购退货单' "
		u8"        WHEN m.type = 'omy' THEN '付款单' "
		u8"        WHEN m.type = 'oce' THEN '其他支出单' "
		u8"    END AS '单据类型', "
		u8"    frame.name AS '所属组织', "
		u8"    m.time AS '单据时间', "
		u8"    m.number AS '单据编号', "
		u8"    m.total AS '单据金额', "
		u8"    m.discount AS '优惠金额', "
		u8"    m.actual AS '应付金额', "
		u8"    m.money AS '实付金额', "
		u8"    m.data AS '备注' ";
	sql += getItemFromClause();
	sql += " LEFT JOIN frame ON m.frame = frame.id ";
	sql += queryItemConditionBuilder(query, params);
	sql += " ORDER BY m.time ASC, m.type ASC ";
	sql += " LIMIT " + std::to_string(((query->pageIndex - 1) * query->pageSize)) + "," + std::to_string(query->pageSize);
	//std::cout << sql << std::endl;
	return sqlSession->executeQuery<SupplierStatementItemDO>(sql, SupplierStatementItemMapper(), params);
}

std::list<SupplierStatementDetailDO> SupplierStatementDAO::selectDetails(std::string type, std::string id)
{
	SqlParams params;
	string sql = "";
	if (type == "buy") {
		sql += " SELECT goods.name, info.attr, info.unit, "
			"    info.price, info.nums, info.dsc, info.total, info.tat, info.tpt "
			" FROM buy_info info "
			" LEFT JOIN goods ON info.goods = goods.id ";
	}
	else if (type == "bre") {
		sql += " SELECT goods.name, info.attr, info.unit, "
			"    info.price, info.nums, info.dsc, info.total, info.tat, info.tpt "
			" FROM bre_info info "
			" LEFT JOIN goods ON info.goods = goods.id ";
	}
	else if (type == "omy") {
		sql += " SELECT account.name, '' as attr, '' as unit, "
			"    info.money as price, 1 as nums, 0 as dsc, info.money as total, 0 as tat, info.money as tpt "
			" FROM omy_info info "
			" LEFT JOIN account ON info.account = account.id ";
	}
	else if(type== "oce"){
		sql += " SELECT iet.name, '' as attr, '' as unit, "
			"    info.money as price, 1 as nums, 0 as dsc, info.money as total, 0 as tat, info.money as tpt "
			" FROM oce_info info "
			" LEFT JOIN iet ON info.iet = iet.id ";
	}
	sql += queryDetailConditionBuilder(id, params);
	//std::cout << sql << std::endl;
	return sqlSession->executeQuery<SupplierStatementDetailDO>(sql, SupplierStatementDetailMapper(), params);
}

