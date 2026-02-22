#pragma once

#ifndef _SUPPLIERSTATEMENTDAO_
#define _SUPPLIERSTATEMENTDAO_

#include "BaseDAO.h"
#include "domain/query/supplier_statement/SupplierStatementQuery.h"
#include "domain/do/supplier_statement/SupplierStatementDO.h"

class SupplierStatementDAO : public BaseDAO
{
private:
	// 单据查询的from部分
	inline std::string getItemFromClause();  
	// 构建统计期初余额查询条件
	inline std::string queryCalcConditionBuilder(const SupplierStatementQuery::Wrapper& query, SqlParams& params);
	// 构建单据查询条件
	inline std::string queryItemConditionBuilder(const SupplierStatementQuery::Wrapper& query, SqlParams& params);
	inline std::string queryDetailConditionBuilder(std::string id, SqlParams& params);

public:
	uint64_t count(const SupplierStatementQuery::Wrapper& query);
	// 统计期初余额
	SupplierStatementBalanceDO balanceCalc(const SupplierStatementQuery::Wrapper& query);
	// 查询单据
	std::list<SupplierStatementItemDO> selectItems(const SupplierStatementQuery::Wrapper& query);
	// 查询明细
	std::list<SupplierStatementDetailDO> selectDetails(std::string type, std::string id);
};

#endif // !_SUPPLIERSTATEMENTDAO_
