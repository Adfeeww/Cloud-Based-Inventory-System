#pragma once

#ifndef _SUPPLIERSTATEMENTCONTROLLER_
#define _SUPPLIERSTATEMENTCONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/supplier_statement/SupplierStatementQuery.h"
#include "domain/dto/supplier_statement/SupplierStatementDTO.h"
#include "domain/vo/supplier_statement/SupplierStatementVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

/**
 * 供应商对账单
 * 涉及表：buy采购单、bre采购退货单、omy付款单、oce其他支出单、xxx_info明细表
 */
class SupplierStatementController : public oatpp::web::server::api::ApiController // 1 继承控制器
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(SupplierStatementController);
	// 3 定义接口
public:
	// 3.1 定义查询接口描述
	ENDPOINT_INFO(querySupplierStatement) {
		// 定义接口标题
		API_DEF_ADD_TITLE(ZH_WORDS_GETTER("supplier_statement.get.summary"));
		// 定义默认授权参数
		API_DEF_ADD_AUTH();
		// 定义响应参数格式
		API_DEF_ADD_RSP_JSON_WRAPPER(SupplierStatementPageJsonVO);
		// 定义标签
		API_DEF_ADD_TAG(ZH_WORDS_GETTER("supplier_statement.tag"));
		// 定义分页查询参数描述
		API_DEF_ADD_PAGE_PARAMS();
		// 定义其他查询参数描述
		// 供应商、明细状态、单据开始日期、单据结束日期
		API_DEF_ADD_QUERY_PARAMS(String, "supplier", ZH_WORDS_GETTER("supplier_statement.request.supplier"), "sy11", true);
		API_DEF_ADD_QUERY_PARAMS(Boolean, "type", ZH_WORDS_GETTER("supplier_statement.request.type"), true, true);
		API_DEF_ADD_QUERY_PARAMS(String, "startTime", ZH_WORDS_GETTER("supplier_statement.request.startTime"), "2025-10-01", false);
		API_DEF_ADD_QUERY_PARAMS(String, "endTime", ZH_WORDS_GETTER("supplier_statement.request.endTime"), "2025-11-30", false);
	}
	// 3.2 定义查询接口处理
	ENDPOINT(API_M_GET, "/supplierStatement", querySupplierStatement, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数为Query领域模型
		API_HANDLER_QUERY_PARAM(userQuery, SupplierStatementQuery, queryParams);
		// 呼叫执行函数响应结果
		API_HANDLER_RESP_VO(execQuerySupplierStatement(userQuery));
	}

	// 3.1 定义导出接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("supplier_statement.export.summary"), exportSupplierStatement, SupplierStatementQuery, Void, ZH_WORDS_GETTER("supplier_statement.tag"));
	// 3.2 定义导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/supplierStatement/export", exportSupplierStatement, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(userQuery, SupplierStatementQuery, queryParams); return execExportSupplierStatement(userQuery););

	// 3.1 定义测试声明式服务调用的接口2描述
	//API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("supplier_statement.query-all.summary"), queryAll, SupplierStatementQuery, SupplierStatementPageJsonVO::Wrapper, API_TAG);
	// 3.2 定义测试声明式服务调用的接口1处理
	//API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/supplier_statement/query-all", queryAll, SupplierStatementQuery, execQueryAll(query, authObject->getPayload()));
private:
	// 3.3 查询数据
	SupplierStatementPageJsonVO::Wrapper execQuerySupplierStatement(const SupplierStatementQuery::Wrapper& query);
	// 3.3 导出数据
	std::shared_ptr<OutgoingResponse> execExportSupplierStatement(const SupplierStatementQuery::Wrapper& query);
	// 3.3 测试声明式服务调用2
	//SupplierStatementPageJsonVO::Wrapper execQueryAll(const SupplierStatementQuery::Wrapper& query, const PayloadDTO& payload);
};

// 0 取消API控制器使用宏
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // _SUPPLIERSTATEMENTCONTROLLER_