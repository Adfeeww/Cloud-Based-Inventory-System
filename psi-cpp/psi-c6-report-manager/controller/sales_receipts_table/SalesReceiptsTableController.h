#pragma once

#ifndef _SALESRECEIPTSTABLECONTROLLER_
#define _SALESRECEIPTSTABLECONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/sales_receipts_table/SalesReceiptsTableQuery.h"
#include "domain/dto/sales_receipts_table/SalesReceiptsTableDTO.h"
#include "domain/vo/sales_receipts_table/SalesReceiptsTableVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

/**
 * 销售收款表
 * 涉及表：sell销售单、sre销售退货单
 */
class SalesReceiptsTableController : public oatpp::web::server::api::ApiController // 1 继承控制器
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(SalesReceiptsTableController);
public: // 3 定义接口
	// 3.1 定义查询接口描述
	ENDPOINT_INFO(querySalesReceiptsTable) {
		// 定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("sales_receipts_table.get.summary"));
		// 定义默认授权参数
		API_DEF_ADD_AUTH();
		// 定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(SalesReceiptsTablePageJsonVO);
		// 定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("sales_receipts_table.tag"));
		// 定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();
		// 定义其他查询参数描述
		// 客户、单据编号、单据开始日期、单据结束日期、核销状态、单据类型
		API_DEF_ADD_QUERY_PARAMS(String, "customer", ZH_WORDS_GETTER("sales_receipts_table.field.customer"), "sy5", false);
		API_DEF_ADD_QUERY_PARAMS(String, "number", ZH_WORDS_GETTER("sales_receipts_table.field.number"), "2510", false);
		API_DEF_ADD_QUERY_PARAMS(String, "startTime", ZH_WORDS_GETTER("sales_receipts_table.field.startTime"), "2025-10-01", false);
		API_DEF_ADD_QUERY_PARAMS(String, "endTime", ZH_WORDS_GETTER("sales_receipts_table.field.endTime"), "2025-11-30", false);
		API_DEF_ADD_QUERY_PARAMS(Int32, "nucleus", ZH_WORDS_GETTER("sales_receipts_table.field.nucleus"), 2, false);
		API_DEF_ADD_QUERY_PARAMS(String, "type", ZH_WORDS_GETTER("sales_receipts_table.field.type"), "sre", false);
	}
	// 3.2 定义查询接口处理
	ENDPOINT(API_M_GET, "/salesReceiptsTable", querySalesReceiptsTable, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(userQuery, SalesReceiptsTableQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQuerySalesReceiptsTable(userQuery));
	}
	
	// 3.1 定义导出接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("sales_receipts_table.export.summary"), exportSalesReceiptsTable, SalesReceiptsTableQuery, Void, ZH_WORDS_GETTER("sales_receipts_table.tag"));
	// 3.2 定义导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/salesReceiptsTable/export", exportSalesReceiptsTable, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(userQuery, SalesReceiptsTableQuery, queryParams); return execExportSalesReceiptsTable(userQuery););


private: // 3.3 定义接口执行函数
	// 3.3 分页查询数据
	SalesReceiptsTablePageJsonVO::Wrapper execQuerySalesReceiptsTable(const SalesReceiptsTableQuery::Wrapper& query);
	// 3.3 导出数据
	std::shared_ptr<OutgoingResponse> execExportSalesReceiptsTable(const SalesReceiptsTableQuery::Wrapper& query);

};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#endif // !_SALESRECEIPTSTABLECONTROLLER_
