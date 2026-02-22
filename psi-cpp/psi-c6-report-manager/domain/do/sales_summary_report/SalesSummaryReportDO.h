#pragma once

#ifndef _SalesSummaryReportDO_H_
#define _SalesSummaryReportDO_H_
#include "../DoInclude.h"

/**
 * 销售汇总表数据模型
 */
class SalesSummaryReportDO :public BaseDO
{
	// 文件唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);

	//商品名称
	MYSQL_SYNTHESIZE(string, goods, Goods);
	//辅助属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	//仓库
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	//单位
	MYSQL_SYNTHESIZE(string, unit, Unit);
	//销售单单价
	MYSQL_SYNTHESIZE(double, sale_price, SalePrice);
	//销售单数量
	MYSQL_SYNTHESIZE(int, sale_nums, SaleNums);
	//销售单金额
	MYSQL_SYNTHESIZE(double, sale_total, SaleTotal);
	//销售退货单单价
	MYSQL_SYNTHESIZE(double, sre_price, SrePrice);
	//销售退货单数量
	MYSQL_SYNTHESIZE(int, sre_nums, SreNums);
	//销售退货单金额
	MYSQL_SYNTHESIZE(double, sre_total, SreTotal);
	//客户
	MYSQL_SYNTHESIZE(string, customer, Customer);
	//用户
	MYSQL_SYNTHESIZE(string, user, User);
	//单据开始时间
	MYSQL_SYNTHESIZE(string, start_time, StartTime);
	//单据结束时间
	MYSQL_SYNTHESIZE(string, end_time, EndTime);
	//关联人员
	MYSQL_SYNTHESIZE(string, people, People);
	//总数量
	MYSQL_SYNTHESIZE(int, total_nums, TotalNums);
	//总金额
	MYSQL_SYNTHESIZE(double, total_amount, TotalAmount);
public:
	SalesSummaryReportDO() : BaseDO("sales_summary_report")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);//代理主键

		MYSQL_ADD_FIELD("goods", "s", goods);
		MYSQL_ADD_FIELD("attr", "s", attr);
		MYSQL_ADD_FIELD("warehouse", "s", warehouse);
		MYSQL_ADD_FIELD("unit", "s", unit);
		MYSQL_ADD_FIELD("sale_price", "d", sale_price);
		MYSQL_ADD_FIELD("sale_nums", "i", sale_nums);
		MYSQL_ADD_FIELD("sale_total", "d", sale_total);
		MYSQL_ADD_FIELD("sre_price", "d", sre_price);
		MYSQL_ADD_FIELD("sre_nums", "i", sre_nums);
		MYSQL_ADD_FIELD("sre_total", "d", sre_total);
		MYSQL_ADD_FIELD("customer", "s", customer);
		MYSQL_ADD_FIELD("user", "s", user);
		MYSQL_ADD_FIELD("start_time", "s", start_time);
		MYSQL_ADD_FIELD("end_time", "s", end_time);
		MYSQL_ADD_FIELD("people", "s", people);
		MYSQL_ADD_FIELD("total_nums", "s", total_nums);
		MYSQL_ADD_FIELD("total_amount", "s", total_amount);
	}
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<SalesSummaryReportDO> PtrSalesSummaryReportDO;

/**
 * 文件视图对象，关联一些外表的字段
 */
class SalesSummaryReportViewDO : public SalesSummaryReportDO {
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<SalesSummaryReportViewDO> PtrSalesSummaryReportViewDO;

#endif // !_SalesSummaryReportDO_H_