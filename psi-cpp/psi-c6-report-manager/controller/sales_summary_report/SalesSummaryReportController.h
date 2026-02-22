#pragma once
#ifndef _SalesSummaryReport_CONTROLLER_
#define _SalesSummaryReport_CONTROLLER_

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sales_summary_report/SalesSummaryReportQuery.h"
#include "domain/dto/sales_summary_report/SalesSummaryReportDTO.h"
#include "domain/vo/sales_summary_report/SalesSummaryReportVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

/*
销售汇总表控制器,有两个接口：获取报表（条件+分页）、导出数据
*/
class SalesSummaryReportController : public oatpp::web::server::api::ApiController
{
	// 定义控制器访问入口
	API_ACCESS_DECLARE(SalesSummaryReportController);

	// 定义接口
public:
	// 1.1 获取报表接口描述
	ENDPOINT_INFO(querySalesSummaryReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("sales_summary_report.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(SalesSummaryReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("sales_summary_report.tags.t1"));
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();
		//其他查询参数
		API_DEF_ADD_QUERY_PARAMS(String, "goods", ZH_WORDS_GETTER("sales_summary_report.field.goods"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "warehouse", ZH_WORDS_GETTER("sales_summary_report.field.warehouse"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "customer", ZH_WORDS_GETTER("sales_summary_report.field.customer"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "user", ZH_WORDS_GETTER("sales_summary_report.field.user"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "start_date", ZH_WORDS_GETTER("sales_summary_report.field.start_date"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "end_date", ZH_WORDS_GETTER("sales_summary_report.field.end_date"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "related", ZH_WORDS_GETTER("sales_summary_report.field.related"), "", false);
		API_DEF_ADD_QUERY_PARAMS(Int32, "according", ZH_WORDS_GETTER("sales_summary_report.field.according"), 0, true);
	}
	// 1.2 获取报表接口处理
	ENDPOINT(API_M_GET, "/sales_summary_report", querySalesSummaryReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(sdrQuery, SalesSummaryReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQuerySSR(sdrQuery));
	}

	// 2.1 导出接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("sales_summary_report.export.summary"),
		exportSalesSummaryReportXlsx,
		SalesSummaryReportQuery,
		Void,
		ZH_WORDS_GETTER("sales_summary_report.tags.t1")
	);

	// 2.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/sales_summary_report/export.summary",
		exportSalesSummaryReportXlsx,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(sdrQuery, SalesSummaryReportQuery, queryParams);
	return execQuerySSRX(sdrQuery);
	)

private:
	//获取报表
	SalesSummaryReportPageVO::Wrapper execQuerySSR(const SalesSummaryReportQuery::Wrapper& query);
	//导出数据
	std::shared_ptr<OutgoingResponse> execQuerySSRX(const SalesSummaryReportQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif //_SalesSummaryReport_CONTROLLER_