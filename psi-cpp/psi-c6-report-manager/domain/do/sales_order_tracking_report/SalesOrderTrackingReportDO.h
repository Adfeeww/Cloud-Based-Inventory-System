#pragma once
#ifndef  _SALES_ORDER_TRACKING_REPORT_DO_
#define _SALES_ORDER_TRACKING_REPORT_DO_
#include "../DoInclude.h"

/**
 * 销售订单跟踪表数据模型
 */
class SalesOrderTrackingReportViewDO :public BaseDO
{
	// 销售订单唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	//1所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	//2客户
	MYSQL_SYNTHESIZE(string, customer, Customer);
	//3单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	//4单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	//5商品名称
	MYSQL_SYNTHESIZE(string, goods, Goods);
	//6辅助属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	//7仓库信息 有所有仓库的名称供选择
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	//8单位
	MYSQL_SYNTHESIZE(string, unit, Unit);
	//9单价
	MYSQL_SYNTHESIZE(double, price, Price);
	//10数量
	MYSQL_SYNTHESIZE(double, nums, Nums);
	//11金额Int32够吗改为Int64？
	MYSQL_SYNTHESIZE(double, total, Total);
	//12出库状态（0:未出库|1:部分出库|2:已出库|3:关闭）  DTO为int
	MYSQL_SYNTHESIZE(string, state, State);
	//13未出库数量
	MYSQL_SYNTHESIZE(double, unshippedQuantity, UnshippedQuantity);
	//14未出库金额Int32够吗改为Int64？
	MYSQL_SYNTHESIZE(double, unshippedAmount, UnshippedAmount);
	//15到货日期
	MYSQL_SYNTHESIZE(string, arrival, Arrival);
	//16备注信息
	MYSQL_SYNTHESIZE(string, data, Data);

	////补充的17折扣率
	//MYSQL_SYNTHESIZE(double, discount, Discount);
	////18折扣额
	//MYSQL_SYNTHESIZE(double, dsc, Dsc);
	//////19金额11有了
	////MYSQL_SYNTHESIZE(double, total, Total);
	////19税率
	//MYSQL_SYNTHESIZE(double, tax, Tax);
	////20税额
	//MYSQL_SYNTHESIZE(double, tat, Tat);
	////21价税合计
	//MYSQL_SYNTHESIZE(double, tpt, Tpt);

public:
	SalesOrderTrackingReportViewDO() : BaseDO("sor")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时 NOT NULL 的字段（__NULL_ABLE__=false）
		MYSQL_ADD_FIELD_NULLABLE("frame", "s", frame, false);
		MYSQL_ADD_FIELD_NULLABLE("customer", "s", customer, false);
		MYSQL_ADD_FIELD_NULLABLE("time", "dt", time, false);
		MYSQL_ADD_FIELD_NULLABLE("number", "s", number, false);
		MYSQL_ADD_FIELD_NULLABLE("goods", "s", goods, false);
		MYSQL_ADD_FIELD_NULLABLE("unit", "s", unit, false);
		MYSQL_ADD_FIELD_NULLABLE("price", "d", price, false);
		MYSQL_ADD_FIELD_NULLABLE("nums", "d", nums, false);
		MYSQL_ADD_FIELD_NULLABLE("total", "d", total, false);
		MYSQL_ADD_FIELD_NULLABLE("state", "i", state, false);
		MYSQL_ADD_FIELD_NULLABLE("arrival", "dt", arrival, false);
		
		/*MYSQL_ADD_FIELD_NULLABLE("discount", "d", discount, false);
		MYSQL_ADD_FIELD_NULLABLE("dsc", "d", dsc, false);
		MYSQL_ADD_FIELD_NULLABLE("tax", "d", tax, false);
		MYSQL_ADD_FIELD_NULLABLE("tat", "d", tat, false);
		MYSQL_ADD_FIELD_NULLABLE("tpt", "d", tpt, false);*/

		// 建表时允许为NULL的字段（__NULL_ABLE__=true）
		MYSQL_ADD_FIELD_NULLABLE("attr", "s", attr, true);
		MYSQL_ADD_FIELD_NULLABLE("warehouse", "s", warehouse, true);
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true);

		MYSQL_ADD_FIELD_NULLABLE("unshippedQuantity", "d", unshippedQuantity, true);
		MYSQL_ADD_FIELD_NULLABLE("unshippedAmount", "d", unshippedAmount, true);
	}
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<SalesOrderTrackingReportViewDO> PtrSalesOrderTrackingReportViewDO;

#endif // _SALES_ORDER_TRACKING_REPORT_DO_