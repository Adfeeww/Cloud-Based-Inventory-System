#pragma once

#ifndef _SALESRECEIPTSTABLEDAO_
#define _SALESRECEIPTSTABLEDAO_

#include "BaseDAO.h"
#include "domain/query/sales_receipts_table/SalesReceiptsTableQuery.h"
#include "domain/do/sales_receipts_table/SalesReceiptsTableDO.h"

class SalesReceiptsTableDAO : public BaseDAO
{
private:
	// 可复用的sql语句
	inline std::string getSelectClause();  // select部分
	inline std::string getFromClause();  // from部分
	inline std::string getJoinClause();  // join部分
	// 查询条件构建器，根据Query对象动态构建查询条件相关参数
	// where部分
	inline std::string queryConditionBuilder(const SalesReceiptsTableQuery::Wrapper& query, SqlParams& params);
	inline std::string getOrderClause();  // order部分
public:
	// 统计数据条数
	uint64_t count(const SalesReceiptsTableQuery::Wrapper& query);
	// 分页查询数据
	std::list<SalesReceiptsTableDO> selectWithPage(const SalesReceiptsTableQuery::Wrapper& query);
	// 查询所有数据（下载）
	std::list<SalesReceiptsTableDO> selectAll(const SalesReceiptsTableQuery::Wrapper& query);
};

#endif // !_SALESRECEIPTSTABLEDAO_
