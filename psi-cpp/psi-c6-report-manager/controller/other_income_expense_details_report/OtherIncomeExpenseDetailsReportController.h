#pragma once
#ifndef _OTHER_INCOME_EXPENSE_DETAILS_REPORT_CONTROLLER_
#define _OTHER_INCOME_EXPENSE_DETAILS_REPORT_CONTROLLER_

/*
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sample/SampleQuery.h"
#include "domain/dto/sample/SampleDTO.h"
#include "domain/vo/sample/SampleVO.h"
*/

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/other_income_expense_details_report/OtherIncomeExpenseDetailsReportQuery.h"
#include "domain/dto/other_income_expense_details_report/OtherIncomeExpenseDetailsReportDTO.h"
#include "domain/vo/other_income_expense_details_report/OtherIncomeExpenseDetailsReportVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG2 ZH_WORDS_GETTER("other_income_expense_details_report.tags.t1")

/*
其他收支明细表控制器
*/
class OtherIncomeExpenseDetailsReportController : public oatpp::web::server::api::ApiController
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(OtherIncomeExpenseDetailsReportController);
	// 3 定义接口
public:
	// 3.1 获取报表接口描述
	ENDPOINT_INFO(queryOtherIncomeExpenseDetailsReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("other_income_expense_details_report.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(OtherIncomeExpenseDetailsReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("other_income_expense_details_report.tags.t1"));
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();

		// 定义其他查询参数描述      暂时放着需要补充完整，已补充
		API_DEF_ADD_QUERY_PARAMS(Int32, "type", ZH_WORDS_GETTER("other_income_expense_details_report.ioce.type"), 2, false);//单据类型(0:其他收入单|1:其他支出单  默认2或其他值都查询)
		API_DEF_ADD_QUERY_PARAMS(String, "number", ZH_WORDS_GETTER("other_income_expense_details_report.ioce.number"), "", false);//单据编号
		API_DEF_ADD_QUERY_PARAMS(String, "startTime", ZH_WORDS_GETTER("other_income_expense_details_report.ioce.startTime"), "", false);//单据开始时间 点击展开日历
		API_DEF_ADD_QUERY_PARAMS(String, "endTime", ZH_WORDS_GETTER("other_income_expense_details_report.ioce.endTime"), "", false);//单据截止时间 点击展开日历
		API_DEF_ADD_QUERY_PARAMS(String, "iet", ZH_WORDS_GETTER("other_income_expense_details_report.ioceinfo.iet"), , false);//收支类别 有所有已有的收支类别供选择
		API_DEF_ADD_QUERY_PARAMS(String, "account", ZH_WORDS_GETTER("other_income_expense_details_report.ioce.account"), "", false);//资金账户
		API_DEF_ADD_QUERY_PARAMS(String, "data", ZH_WORDS_GETTER("other_income_expense_details_report.ioce.data"), "", false);//备注信息
	}
	// 3.2 获取查询接口处理
	ENDPOINT(API_M_GET, "/otherIncomeExpenseDetailsReport", queryOtherIncomeExpenseDetailsReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(oiedrQuery, OtherIncomeExpenseDetailsReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQueryOIEDR(oiedrQuery));
	}


	// 3.1 导出接口描述 导出全部
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("other_income_expense_details_report.export.summary"),
		exportOtherIncomeExpenseDetailsReportXlsx, OtherIncomeExpenseDetailsReportQuery, Void, API_TAG2
	);
	// 3.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/otherIncomeExpenseDetailsReport/export.xlsx", exportOtherIncomeExpenseDetailsReportXlsx, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(oiedrQuery, OtherIncomeExpenseDetailsReportQuery, queryParams);
		return execQueryOIEDRX(oiedrQuery);)

private:
	OtherIncomeExpenseDetailsReportPageVO::Wrapper execQueryOIEDR(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query);
	std::shared_ptr<OutgoingResponse> execQueryOIEDRX(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif //_OTHER_INCOME_EXPENSE_DETAILS_REPORT_CONTROLLER_