#pragma once

#ifndef _PROCUREMENT_SUMMARY_LIST_DO_
#define _PROCUREMENT_SUMMARY_LIST_DO_
#include "../DoInclude.h"

/**
 * 采购汇总表数据库实体类
 */
class ProcurementSummaryListDO : public BaseDO
{
	// 商品名称
	MYSQL_SYNTHESIZE(string, goods, Goods);
	// 辅助属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	// 仓库信息
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	// 单位
	MYSQL_SYNTHESIZE(string, unit, Unit);
	// 采购单价
	MYSQL_SYNTHESIZE(double, buyPrice, BuyPrice);
	// 采购数量
	MYSQL_SYNTHESIZE(double, buyNums, BuyNums);
	// 采购金额
	MYSQL_SYNTHESIZE(double, buyAmount, BuyAmount);
public:
	ProcurementSummaryListDO() : BaseDO("buy_info")
	{
		MYSQL_ADD_FIELD("goods", "s", goods);
		MYSQL_ADD_FIELD("attr", "s", attr);
		MYSQL_ADD_FIELD("warehouse", "s", warehouse);
		MYSQL_ADD_FIELD("unit", "s", unit);
		MYSQL_ADD_FIELD("price", "d", buyPrice);
		MYSQL_ADD_FIELD("nums", "d", buyNums);
		MYSQL_ADD_FIELD("total", "d", buyAmount);
	}
};

// 给SampleDO智能指针设定一个别名方便使用
typedef std::shared_ptr<ProcurementSummaryListDO> PtrProcurementSummaryListDO;

/**
 * 采购汇总表视图对象，关联一些外表的字段
 */
class ProcurementSummaryListViewDO : public ProcurementSummaryListDO
{
	// 退货单价
	MYSQL_SYNTHESIZE(double, brePrice, BrePrice);
	// 退货数量
	MYSQL_SYNTHESIZE(double, breNums, BreNums);
	// 退货金额
	MYSQL_SYNTHESIZE(double, breAmount, BreAmount);
	// 汇总数量
	MYSQL_SYNTHESIZE(double, totalNums, TotalNums);
	// 汇总金额
	MYSQL_SYNTHESIZE(double, totalAmount, TotalAmount);
	// 供应商
	MYSQL_SYNTHESIZE(string, supplier, Supplier);
	// 用户
	MYSQL_SYNTHESIZE(string, usre, User);
	// 人员
	MYSQL_SYNTHESIZE(string, people, People);

	MYSQL_SYNTHESIZE(double, buyTotalAmount, BuyTotalAmount);
	MYSQL_SYNTHESIZE(double, breTotalAmount, BreTotalAmount);
	MYSQL_SYNTHESIZE(double, summaryAmount, SummaryAmount);
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<ProcurementSummaryListViewDO> PtrProcurementSummaryListViewDO;

#endif // !_PROCUREMENT_SUMMARY_LIST_DO_