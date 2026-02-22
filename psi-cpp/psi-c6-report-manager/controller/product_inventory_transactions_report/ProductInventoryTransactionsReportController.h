#pragma once
#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_CONTRLLER_H_
#define	_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_CONTRLLER_H_

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/product_inventory_transactions_report/ProductInventoryTransactionsReportQuery.h"
#include "domain/dto/product_inventory_transactions_report/ProductInventoryTransactionsReportDTO.h"
#include "domain/vo/product_inventory_transactions_report/ProductInventoryTransactionsReportVO.h"


#include OATPP_CODEGEN_BEGIN(ApiController)

/*
采购付款表控制器
*/
class ProductInventoryTransactionsReportController : public oatpp::web::server::api::ApiController
{
	// 定义控制器访问入口
	API_ACCESS_DECLARE(ProductInventoryTransactionsReportController);
	//  定义接口
public:
	// 获取报表接口描述
	ENDPOINT_INFO(queryProductInventoryTransactionsReport) {
		//定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("product_inventory_transactions_report.get.summary"));
		//定义默认授权参数
		API_DEF_ADD_AUTH();
		//定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(ProductInventoryTransactionsReportPageVO);
		//定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("product_inventory_transactions_report.tags.t1"));
		//定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();


		// 供应商
		API_DEF_ADD_QUERY_PARAMS(String, "seller", ZH_WORDS_GETTER("product_inventory_transactions_report.field.seller"), "", false);
		// 单据编号
		API_DEF_ADD_QUERY_PARAMS(String, "number", ZH_WORDS_GETTER("product_inventory_transactions_report.field.number"), "", false);
		// 起始日期
		API_DEF_ADD_QUERY_PARAMS(String, "start_date", ZH_WORDS_GETTER("product_inventory_transactions_report.field.start_date"), "", false);
		// 结束日期 
		API_DEF_ADD_QUERY_PARAMS(String, "end_date", ZH_WORDS_GETTER("product_inventory_transactions_report.field.end_date"), "", false);
		// 核销状态 
		API_DEF_ADD_QUERY_PARAMS(String, "verification_status", ZH_WORDS_GETTER("product_inventory_transactions_report.field.verification_status"), "", false);
		// 单据类型
		API_DEF_ADD_QUERY_PARAMS(String, "bill_type", ZH_WORDS_GETTER("product_inventory_transactions_report.field.bill_type"), "", false);
	}
	// 获取查询接口处理
	ENDPOINT(API_M_GET, "/product_inventory_transactions_report", queryProductInventoryTransactionsReport, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(pitrQuery, ProductInventoryTransactionsReportQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQueryPITR(pitrQuery));
	}

	// 导出接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("product_inventory_transactions_report.export.summary"),
		exportProductInventoryTransactionsReportXlsx,
		ProductInventoryTransactionsReportQuery,
		Void,
		ZH_WORDS_GETTER("product_inventory_transactions_report.tags.t1")
	);
	// 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/product_inventory_transactions_report/export.xlsx",
		exportProductInventoryTransactionsReportXlsx,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(pitrQuery, ProductInventoryTransactionsReportQuery, queryParams);
	return execQueryPITRX(pitrQuery);
		)

private:
	ProductInventoryTransactionsReportPageVO::Wrapper execQueryPITR(const ProductInventoryTransactionsReportQuery::Wrapper& query);
	std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> execQueryPITRX(const ProductInventoryTransactionsReportQuery::Wrapper& query);

};

#include OATPP_CODEGEN_END(ApiController)

#endif // !_PRODUCTINVENTORYTRANSACTIONSREPORTCONTRLLER_H_