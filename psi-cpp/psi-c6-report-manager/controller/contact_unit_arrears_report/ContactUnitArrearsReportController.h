#pragma once
#ifndef _CONTACT_UNIT_ARREARS_REPORT_CONTROLLER_
#define _CONTACT_UNIT_ARREARS_REPORT_CONTROLLER_

/*
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sample/SampleQuery.h"
#include "domain/dto/sample/SampleDTO.h"
#include "domain/vo/sample/SampleVO.h"
*/

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/contact_unit_arrears_report/ContactUnitArrearsReportQuery.h"
#include "domain/dto/contact_unit_arrears_report/ContactUnitArrearsReportDTO.h"
#include "domain/vo/contact_unit_arrears_report/ContactUnitArrearsReportVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("contact_unit_arrears_report.tag")

/*
往来单位欠款表控制器
*/
class ContactUnitArrearsReportController : public oatpp::web::server::api::ApiController
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(ContactUnitArrearsReportController);
	// 3 定义接口
public:
	// 3.1 获取报表接口描述
	ENDPOINT_INFO(queryContactUnitArrearsReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("contact_unit_arrears_report.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(ContactUnitArrearsReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(API_TAG);
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();

		// 定义其他查询参数描述      暂时放着需要补充完整，已补充
		API_DEF_ADD_QUERY_PARAMS(String, "name", ZH_WORDS_GETTER("contact_unit_arrears_report.cs.name"), "", false);//单位名称
		API_DEF_ADD_QUERY_PARAMS(String, "number", ZH_WORDS_GETTER("contact_unit_arrears_report.cs.number"), "", false);//单位编号
		API_DEF_ADD_QUERY_PARAMS(Int32, "contactType", ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType"), 2, false);//单位类型（0|客户，1|供应商，默认2或其它值都查询）
		API_DEF_ADD_QUERY_PARAMS(String, "data", ZH_WORDS_GETTER("contact_unit_arrears_report.cs.data"), "", false);//备注信息
	}
	// 3.2 获取查询接口处理
	ENDPOINT(API_M_GET, "/contactUnitArrearsReport", queryContactUnitArrearsReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(cuarQuery, ContactUnitArrearsReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQueryCUAR(cuarQuery));
	}


	// 3.1 导出接口描述 导出全部
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("contact_unit_arrears_report.export.summary"),
		exportContactUnitArrearsReportXlsx, ContactUnitArrearsReportQuery, Void, API_TAG
	);
	// 3.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/contactUnitArrearsReport/export.xlsx", exportContactUnitArrearsReportXlsx, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(cuarQuery, ContactUnitArrearsReportQuery, queryParams);
	return execQueryCUARX(cuarQuery);)

private:
	ContactUnitArrearsReportPageVO::Wrapper execQueryCUAR(const ContactUnitArrearsReportQuery::Wrapper& query);
	std::shared_ptr<OutgoingResponse> execQueryCUARX(const ContactUnitArrearsReportQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // _CONTACT_UNIT_ARREARS_REPORT_CONTROLLER_