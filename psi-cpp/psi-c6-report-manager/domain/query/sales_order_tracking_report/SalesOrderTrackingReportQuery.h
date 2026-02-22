#pragma once
#ifndef _SALES_ORDER_TRACKING_REPORT_QUERY_
#define _SALES_ORDER_TRACKING_REPORT_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
销售订单跟踪表导出对象（导出所需的字段暂时定为查询所需字段）
*/
class SalesOrderTrackingReportQuery : public PageQuery
{
	DTO_INIT(SalesOrderTrackingReportQuery, PageQuery);

	//1客户
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.customer");
	}
	//2商品名称
	DTO_FIELD(String, goods);
	DTO_FIELD_INFO(goods) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.goods");
	}
	//3单据编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.number");
	}
	//4出库状态（0:未出库|1:部分出库|2:已出库|3:关闭）选择序号int
	DTO_FIELD(Int32, state);
	DTO_FIELD_INFO(state) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.state");
	}
	//5单据开始时间
	DTO_FIELD(String, orderStartTime);
	DTO_FIELD_INFO(orderStartTime) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.orderStartTime");
	}
	//6单据结束时间
	DTO_FIELD(String, orderEndTime);
	DTO_FIELD_INFO(orderEndTime) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.orderEndTime");
	}
	//7开始到货日期
	DTO_FIELD(String, arrivalStart);
	DTO_FIELD_INFO(arrivalStart) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.arrivalStart");
	}
	//8结束到货日期
	DTO_FIELD(String, arrivalEnd);
	DTO_FIELD_INFO(arrivalEnd) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.arrivalEnd");
	}
	//9仓库信息 有所有仓库的名称供选择int改为string
	DTO_FIELD(String, warehouse);
	DTO_FIELD_INFO(warehouse) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.warehouse");
	}
	//10排序方式默认是0单据排序,还有1商品排序
	DTO_FIELD(Int32, sortType);
	DTO_FIELD_INFO(sortType) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.sortType");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif //_SALES_ORDER_TRACKING_REPORT_QUERY_