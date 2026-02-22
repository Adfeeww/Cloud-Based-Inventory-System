#pragma once

/*

*/
#ifndef _Account_Partners_CONTROLLER_H_
#define _Account_Partners_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "ApiHelper.h"
#include "domain/query/Account_P/Account_PartnersQuery.h"
#include "domain/vo/Account_P/Account_PartnersVO.h"
#include"domain/dto/Account_P/Account_PartnersDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

/**
 * 文件操作示例接口
 */
class Account_PartnersController : public oatpp::web::server::api::ApiController
{
	// 定义控制器访问入口
	API_ACCESS_DECLARE(Account_PartnersController);
public://定义接口
	// 定义查询所有用户信息接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("Account_Partners.query-all.summary"), queryAllAccount_Partners, Account_PartnersQuery, Account_PartnersPageJsonVO::Wrapper, ZH_WORDS_GETTER("Account_Partners.tag"));
	// 定义查询所有用户信息接口端点
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/Account_Partners/query-all", queryAllAccount_Partners, Account_PartnersQuery, executeQueryAll(query));
	// 3.1 导出接口描述 导出全部不分页
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("Account_Partners.export.summary"),
		Account_PartnersXlsx,
		Account_PartnersQuery,
		Void,
		ZH_WORDS_GETTER("Account_Partners.tag")
	);

	// 3.2 导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET,
		"/Acoount_Partners/export.xlsx",
		Account_PartnersXlsx,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(query, Account_PartnersQuery, queryParams)
		// 注意：宏参数之间用逗号分隔，最后一项不要加分号
		// 执行函数调用需放在宏展开体内
		return executeExportAccount_Partners(query);
	);



private: // 定义接口执行函数
	// 查询所有
	Account_PartnersPageJsonVO::Wrapper executeQueryAll(const Account_PartnersQuery::Wrapper& Account_PartnersQuery);
	// 导出.xlsx文件
	std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> executeExportAccount_Partners(const Account_PartnersQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController)

#undef API_TAG

#endif // !_Account_PartnersCONTROLLER_H_
