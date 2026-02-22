#pragma once
#ifndef _SALES_ORDER_TRACKING_REPORT_DTO_
#define _SALES_ORDER_TRACKING_REPORT_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


/*
销售订单跟踪表新增数据传输对象（一个对象所具有的所有字段）
*/
class SalesOrderTrackingReportDTO : public oatpp::DTO
{
	DTO_INIT(SalesOrderTrackingReportDTO, DTO);

	/*
		DTO_FIELD_INFO(sex) {
		info->description = ZH_WORDS_GETTER("sample.field.sex");
	}
	*/
	//1所属组织
	DTO_FIELD(String, frame);
	DTO_FIELD_INFO(frame) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.frame");
	}
	//2客户
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.customer");
	}
	//3单据时间
	DTO_FIELD(String, time);
	DTO_FIELD_INFO(time) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.time");
	}
	//4单据编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.number");
	}
	//5商品名称
	DTO_FIELD(String, goods);
	DTO_FIELD_INFO(goods) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.goods");
	}
	//6辅助属性
	DTO_FIELD(String, attr);
	DTO_FIELD_INFO(attr) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.attr");
	}
	//7仓库信息 有所有仓库的名称供选择
	DTO_FIELD(String, warehouse);
	DTO_FIELD_INFO(warehouse) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.warehouse");
	}
	//8单位
	DTO_FIELD(String, unit);
	DTO_FIELD_INFO(unit) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.unit");
	}
	//9单价
	DTO_FIELD(Float64, price);
	DTO_FIELD_INFO(price) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.price");
	}
	//10数量
	DTO_FIELD(Float64, nums);
	DTO_FIELD_INFO(nums) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.nums");
	}
	//11金额Int32够吗改为Float64？
	DTO_FIELD(Float64, total);
	DTO_FIELD_INFO(total) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.total");
	}
	//12出库状态（0:未出库|1:部分出库|2:已出库|3:关闭）
	DTO_FIELD(String, state);
	DTO_FIELD_INFO(state) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.state");
	}
	//13未出库数量
	DTO_FIELD(Float64, unshippedQuantity);
	DTO_FIELD_INFO(unshippedQuantity) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.unshippedQuantity");
	}
	//14未出库金额Int32够吗改为Int64？
	DTO_FIELD(Float64, unshippedAmount);
	DTO_FIELD_INFO(unshippedAmount) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.unshippedAmount");
	}
	//15到货日期
	DTO_FIELD(String, arrival);
	DTO_FIELD_INFO(arrival) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.arrival");
	}
	//16备注信息
	DTO_FIELD(String, data);
	DTO_FIELD_INFO(data) {
		info->description = ZH_WORDS_GETTER("sales_order_tracking_report.sor.data");
	}
};

/*
* 销售订单跟踪表传输对象
*/
class SalesOrderTrackingReportPageDTO : public PageDTO<SalesOrderTrackingReportDTO::Wrapper>
{
	DTO_INIT(SalesOrderTrackingReportPageDTO, PageDTO<SalesOrderTrackingReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_SALES_ORDER_TRACKING_REPORT_DTO_