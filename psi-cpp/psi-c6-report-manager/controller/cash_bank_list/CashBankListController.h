#pragma once

#ifndef _CASH_BANK_LIST_CONTROLLER_
#define _CASH_BANK_LIST_CONTROLLER_

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/cash_bank_list/CashBankListQuery.h"
#include "domain/dto/cash_bank_list/CashBankListDTO.h"
#include "domain/vo/cash_bank_list/CashBankListVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController) 

class CashBankListController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(CashBankListController);
public:
	// 定义查询接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("cashBank.query.summary"), queryCashBankList, CashBankListQuery, CashBankListPageJsonVO::Wrapper, ZH_WORDS_GETTER("cashBank.tag"));
	// 定义查询接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/cashBank/query", queryCashBankList, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(userQuery, CashBankListQuery, queryParams); API_HANDLER_RESP_VO(execQueryCashBankList(userQuery)););

	// 定义导出接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("cashBank.export.summary"), exportCashBankList, CashBankListQuery, CashBankListPageJsonVO::Wrapper, ZH_WORDS_GETTER("cashBank.tag"));
	// 定义导出接口处理
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/cashBank/export", exportCashBankList, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(userQuery, CashBankListQuery, queryParams); return execExportCashBankList(userQuery););

private:
	CashBankListPageJsonVO::Wrapper execQueryCashBankList(const CashBankListQuery::Wrapper& query);
	std::shared_ptr<OutgoingResponse> execExportCashBankList(const CashBankListQuery::Wrapper& query);
};

#include OATPP_CODEGEN_END(ApiController)

#endif // !_CASHBANKLIST_CONTROLLER_
