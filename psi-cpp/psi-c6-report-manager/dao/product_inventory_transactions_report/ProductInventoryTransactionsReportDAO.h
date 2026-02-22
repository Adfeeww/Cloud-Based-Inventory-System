#pragma once
#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DAO_H
#define _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DAO_H
#include "BaseDAO.h"
#include <string>
#include <memory>
#include "../../domain/do/product_inventory_transactions_report/ProductInventoryTransactionsReportDO.h"
#include "../../domain/query/product_inventory_transactions_report/ProductInventoryTransactionsReportQuery.h"

/**
 * 采购付款表数据库操作实现
 */
class ProductInventoryTransactionsReportDAO : public BaseDAO
{
public:
	// 分页查询数据
	std::list<PtrPitrViewDO> selectWithPage(const ProductInventoryTransactionsReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize);

	// 统计数据条数
	uint64_t count(const ProductInventoryTransactionsReportQuery::Wrapper& query);
private:
	inline std::string queryConditionBuilder(const ProductInventoryTransactionsReportQuery::Wrapper& query, SqlParams& params);
};

#endif // !_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DAO_H