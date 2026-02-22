#pragma once

#ifndef INVENTORY_BALANCE_REPORT_DO_H
#define INVENTORY_BALANCE_REPORT_DO_H

#include "../DoInclude.h"

/**
 * 商品库存余额报表视图类    ---DO类用于数据库映射
 * 每个记录代表一个商品在一个仓库的库存信息
 * 在Service层按商品分组，将仓库数据聚合成列表
 */
class InventoryBalanceReportViewDO : public BaseDO
{
	// 商品编号
	MYSQL_SYNTHESIZE(string, number, Number);
	// 商品名称
	MYSQL_SYNTHESIZE(string, name, Name);
	// 单位
	MYSQL_SYNTHESIZE(string, unit, Unit);
	// 仓库名称
	MYSQL_SYNTHESIZE(string, warehouse_name, WarehouseName);
	// 成本（平均成本=总成本/数量）
	MYSQL_SYNTHESIZE(double, cost, Cost);
	// 数量
	MYSQL_SYNTHESIZE(double, qty, Qty);
	// 总成本
	MYSQL_SYNTHESIZE(double, total_cost, TotalCost);

public:
	// 构造函数
	InventoryBalanceReportViewDO() : BaseDO(std::string("")) {}
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<InventoryBalanceReportViewDO> InventoryBalanceReportViewDOPtr;

#endif // INVENTORY_BALANCE_REPORT_DO_H