#pragma once
#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_CONTROLLER_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_CONTROLLER_

/*
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sample/SampleQuery.h"
#include "domain/dto/sample/SampleDTO.h"
#include "domain/vo/sample/SampleVO.h"
*/

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/accounts_receivable_detail_report/AccountsReceivableDetailReportQuery.h"
#include "domain/dto/accounts_receivable_detail_report/AccountsReceivableDetailReportDTO.h"
#include "domain/vo/accounts_receivable_detail_report/AccountsReceivableDetailReportVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("accounts_receivable_detail_report.tag")

/*
应收账款明细表控制器
*/
class AccountsReceivableDetailReportController : public oatpp::web::server::api::ApiController
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(AccountsReceivableDetailReportController);
	// 3 定义接口
public:
	// 3.1 获取报表接口描述
	ENDPOINT_INFO(queryAccountsReceivableDetailReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("accounts_receivable_detail_report.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(AccountsReceivableDetailReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(API_TAG);
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();

		// 定义其他查询参数描述      暂时放着需要补充完整，已补充
		API_DEF_ADD_QUERY_PARAMS(String, "customer", ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.customer"), "", false);//客户
		API_DEF_ADD_QUERY_PARAMS(Int32, "custType", ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.custType"), 0, false);//客户类型(0:全部客户|1:欠款客户  默认0或其他值查询全部客户)
		API_DEF_ADD_QUERY_PARAMS(String, "startTime", ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.startTime"), "", false);//单据开始时间 点击展开时间
		API_DEF_ADD_QUERY_PARAMS(String, "endTime", ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.endTime"), "", false);//单据结束时间 点击展开时间
	}
	// 3.2 获取查询接口处理
	ENDPOINT(API_M_GET, "/accountsReceivableDetailReport", queryAccountsReceivableDetailReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(ardrQuery, AccountsReceivableDetailReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQueryARDR(ardrQuery));
	}


	// 3.1 导出接口描述 导出全部
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("accounts_receivable_detail_report.export.summary"),
		exportAccountsReceivableDetailReportXlsx, AccountsReceivableDetailReportQuery, Void, API_TAG
	);
	// 3.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/accountsReceivableDetailReport/export.xlsx", exportAccountsReceivableDetailReportXlsx, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(ardrQuery, AccountsReceivableDetailReportQuery, queryParams);
	return execQueryARDRX(ardrQuery);)

private:
	AccountsReceivableDetailReportPageVO::Wrapper execQueryARDR(const AccountsReceivableDetailReportQuery::Wrapper& query);
	std::shared_ptr<OutgoingResponse> execQueryARDRX(const AccountsReceivableDetailReportQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_CONTROLLER_