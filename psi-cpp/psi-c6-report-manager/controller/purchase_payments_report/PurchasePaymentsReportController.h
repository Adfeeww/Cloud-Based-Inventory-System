#pragma once
#ifndef _PURCHASE_PAYMENTS_REPORT_CONTROLLER_H_
#define	_PURCHASE_PAYMENTS_REPORT_CONTROLLER_H_

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/purchase_payments_report/PurchasePaymentsReportQuery.h"
#include "domain/dto/purchase_payments_report/PurchasePaymentsReportDTO.h"
#include "domain/vo/purchase_payments_report/PurchasePaymentsReportVO.h"


#include OATPP_CODEGEN_BEGIN(ApiController)

/*
商品收发明细表控制器
*/
class PurchasePaymentsReportController : public oatpp::web::server::api::ApiController
{
	// 定义控制器访问入口
	API_ACCESS_DECLARE(PurchasePaymentsReportController);
	//  定义接口
public:
	// 获取报表接口描述
	ENDPOINT_INFO(queryPurchasePaymentsReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("purchase_payments_report.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(PurchasePaymentsReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("purchase_payments_report.tags.t1"));
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();

		//商品名称
		API_DEF_ADD_QUERY_PARAMS(String, "goods", ZH_WORDS_GETTER("account_payable_aging_report.field.goods"), "", false);
		//仓库信息
		API_DEF_ADD_QUERY_PARAMS(String, "warehouse_information", ZH_WORDS_GETTER("account_payable_aging_report.field.warehouse_information"), "", false);
		//起始日期
		API_DEF_ADD_QUERY_PARAMS(String, "start_date", ZH_WORDS_GETTER("account_payable_aging_report.field.start_date"), "", false);
		//结束日期
		API_DEF_ADD_QUERY_PARAMS(String, "end_date", ZH_WORDS_GETTER("account_payable_aging_report.field.end_date"), "", false);
		//单据类型
		API_DEF_ADD_QUERY_PARAMS(String, "bill_type", ZH_WORDS_GETTER("account_payable_aging_report.field.bill_type"), "buy", true);
	}
	// 获取查询接口处理
	ENDPOINT(API_M_GET, "/purchase_payments_report", queryPurchasePaymentsReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(pprQuery, PurchasePaymentsReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQueryPPR(pprQuery));
	}

	// 导出接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("purchase_payments_report.export.summary"),
		exportPurchasePaymentsReportXlsx, 
		PurchasePaymentsReportQuery, 
		Void, 
		ZH_WORDS_GETTER("purchase_payments_report.tags.t1")
	);
	// 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/purchase_payments_report/export.xlsx",
		exportPurchasePaymentsReportXlsx, 
		QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(pprQuery, PurchasePaymentsReportQuery, queryParams);
	return execQueryPPRX(pprQuery);
		)

private:
	PurchasePaymentsReportPageVO::Wrapper execQueryPPR(const PurchasePaymentsReportQuery::Wrapper& query);
	std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> execQueryPPRX(const PurchasePaymentsReportQuery::Wrapper& query);

};

#include OATPP_CODEGEN_END(ApiController)

#endif // !_PURCHASE_PAYMENTS_REPORT_CONTROLLER_H_