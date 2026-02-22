#pragma once
#ifndef INVENTORY_BALANCE_REPORT_DAO_H
#define INVENTORY_BALANCE_REPORT_DAO_H

#include "BaseDAO.h"
#include "../../domain/do/inventory_balance_report/InventoryBalanceReportDO.h"
#include "../../domain/query/inventory_balance_report/InventoryBalanceReportQuery.h"

/**
 * 库存余额报表数据库操作实现
 */
class InventoryBalanceReportDAO : public BaseDAO
{
public:
	// 统计商品数量（用于分页总数）
	uint64_t count(const InventoryBalanceReportQuery::Wrapper& query);
	// 分页查询数据（按商品分页，返回当前页商品的仓库数据）
	std::list<InventoryBalanceReportViewDOPtr> selectWithPage(const InventoryBalanceReportQuery::Wrapper& query);
};

#endif // !INVENTORY_BALANCE_REPORT_DAO_H