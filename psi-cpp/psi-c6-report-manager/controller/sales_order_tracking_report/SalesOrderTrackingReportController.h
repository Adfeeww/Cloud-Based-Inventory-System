#pragma once
#ifndef _SALES_ORDER_TRACKING_REPORT_CONTROLLER_
#define _SALES_ORDER_TRACKING_REPORT_CONTROLLER_

/*
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sample/SampleQuery.h"
#include "domain/dto/sample/SampleDTO.h"
#include "domain/vo/sample/SampleVO.h"
*/

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sales_order_tracking_report/SalesOrderTrackingReportQuery.h"
#include "domain/dto/sales_order_tracking_report/SalesOrderTrackingReportDTO.h"
#include "domain/vo/sales_order_tracking_report/SalesOrderTrackingReportVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("sales_order_tracking_report.tags.t1")

/*
销售订单跟踪表控制器
*/
class SalesOrderTrackingReportController : public oatpp::web::server::api::ApiController
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(SalesOrderTrackingReportController);
	// 3 定义接口
public:
	// 3.1 获取报表接口描述
	ENDPOINT_INFO(querySalesOrderTrackingReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("sales_order_tracking_report.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(SalesOrderTrackingReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("sales_order_tracking_report.tags.t1"));
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();

		// 定义其他查询参数描述      暂时放着需要补充完整，已补充
		API_DEF_ADD_QUERY_PARAMS(String, "customer", ZH_WORDS_GETTER("sales_order_tracking_report.sor.customer"), "", false);//客户
		API_DEF_ADD_QUERY_PARAMS(String, "goods", ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.goods"), "", false);//商品名称
		API_DEF_ADD_QUERY_PARAMS(String, "number", ZH_WORDS_GETTER("sales_order_tracking_report.sor.number"), "", false);//订单编号
		API_DEF_ADD_QUERY_PARAMS(Int32, "state", ZH_WORDS_GETTER("sales_order_tracking_report.sor.state"), 4, false);//出库状态(0:未出库|1:部分出库|2:已出库|3:关闭  默认4或其他值都查询)
		API_DEF_ADD_QUERY_PARAMS(String, "orderStartTime", ZH_WORDS_GETTER("sales_order_tracking_report.sor.orderStartTime"), "", false);//订单开始日期 点击展开日历
		API_DEF_ADD_QUERY_PARAMS(String, "orderEndTime", ZH_WORDS_GETTER("sales_order_tracking_report.sor.orderEndTime"), "", false);//订单结束日期 点击展开日历
		API_DEF_ADD_QUERY_PARAMS(String, "arrivalStart", ZH_WORDS_GETTER("sales_order_tracking_report.sor.arrivalStart"), "", false);//到货开始日期 点击展开日历
		API_DEF_ADD_QUERY_PARAMS(String, "arrivalEnd", ZH_WORDS_GETTER("sales_order_tracking_report.sor.arrivalEnd"), "", false);//到货结束日期 点击展开日历
		API_DEF_ADD_QUERY_PARAMS(String, "warehouse", ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.warehouse"), , false);//仓库信息 有所有仓库的名称供选择
		API_DEF_ADD_QUERY_PARAMS(Int32, "sortType", ZH_WORDS_GETTER("sales_order_tracking_report.sor.sortType"), 0, false);//排序方式(0:单据排序：按单据时间降序，再按订单ID降序|1:商品排序：按商品名称升序，再按单据时间降序  默认0或其他值都按单据排序)
	}
	// 3.2 获取查询接口处理
	ENDPOINT(API_M_GET, "/salesOrderTrackingReport", querySalesOrderTrackingReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(sotrQuery, SalesOrderTrackingReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQuerySOTR(sotrQuery));
	}


	// 3.1 导出接口描述 导出全部
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("sales_order_tracking_report.export.summary"),
		exportSalesOrderTrackingReportXlsx,SalesOrderTrackingReportQuery,Void,API_TAG
	);
	// 3.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/salesOrderTrackingReport/export.xlsx", exportSalesOrderTrackingReportXlsx,QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(sotrQuery, SalesOrderTrackingReportQuery, queryParams);
		return execQuerySOTRX(sotrQuery);)

private:
	SalesOrderTrackingReportPageVO::Wrapper execQuerySOTR(const SalesOrderTrackingReportQuery::Wrapper& query);
	std::shared_ptr<OutgoingResponse> execQuerySOTRX(const SalesOrderTrackingReportQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif //_SALES_ORDER_TRACKING_REPORT_CONTROLLER_