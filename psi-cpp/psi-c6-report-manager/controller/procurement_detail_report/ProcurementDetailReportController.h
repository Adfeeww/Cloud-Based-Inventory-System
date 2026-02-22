#pragma once
#ifndef _SAMPLE_CONTROLLER1_
#define _SAMPLE_CONTROLLER1_

//YoAke

/*
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sample/SampleQuery.h"
#include "domain/dto/sample/SampleDTO.h"
#include "domain/vo/sample/SampleVO.h"
*/

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/procurement_detail_report/ProcurementDetailReportQuery.h"
#include "domain/dto/procurement_detail_report/ProcurementDetailReportDTO.h"
#include "domain/vo/procurement_detail_report/ProcurementDetailReportVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

/*
销售明细表控制器
*/
class ProcurementDetailReportController : public oatpp::web::server::api::ApiController
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(ProcurementDetailReportController);
	// 3 定义接口
public:
	// 3.1 获取报表接口描述
	ENDPOINT_INFO(queryProcurementDetailReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("sales_detail_repory.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(ProcurementDetailReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("sales_detail_repory.tags.t1"));
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();

		API_DEF_ADD_QUERY_PARAMS(String, "customer", ZH_WORDS_GETTER("procurement_tracking.query.customer"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "goods", ZH_WORDS_GETTER("procurement_tracking.query.goods"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "number", ZH_WORDS_GETTER("procurement_tracking.query.number"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "warehouse", ZH_WORDS_GETTER("procurement_tracking.query.warehouse"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "startDate", ZH_WORDS_GETTER("procurement_tracking.query.start_date"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "endDate", ZH_WORDS_GETTER("procurement_tracking.query.end_date"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "billType", ZH_WORDS_GETTER("procurement_tracking.query.bill_type"), "", false);
		API_DEF_ADD_QUERY_PARAMS(String, "datas", ZH_WORDS_GETTER("procurement_tracking.query.data"), "", false);
	}
	// 3.2 获取报表接口处理
	ENDPOINT(API_M_GET, "/salesDetailReport", queryProcurementDetailReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(sdrQuery, ProcurementDetailReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQuerySDR(sdrQuery));
	}

	// 3.1 导出接口描述 导出全部不分页
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("sales_detail_repory.exportxlsx.summary"),
		exportSaleDetailReportXlsx,
		ProcurementDetailReportQuery,
		Void,
		ZH_WORDS_GETTER("sales_detail_repory.tags.t1")
	);

	// 3.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/salesDetailReport/exportXlsx",
		exportSaleDetailReportXlsx,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(sdrQuery, ProcurementDetailReportQuery, queryParams);
	return execQuerySDRX(sdrQuery);
		)

private:
	ProcurementDetailReportPageVO::Wrapper execQuerySDR(const ProcurementDetailReportQuery::Wrapper& query);
	std::shared_ptr<OutgoingResponse> execQuerySDRX(const ProcurementDetailReportQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#undef API_TAG
#undef API_TAG2

#endif //_SAMPLE_CONTROLLER_