#include "stdafx.h"
#include "AccountController.h"

// 该文件实现 AccountController 中声明的接口执行函数
AccountPageJsonVO::Wrapper AccountController::executeQueryAll(const AccountQuery::Wrapper& AccountQuery) {
	return {};
}

//导出接口
//std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> AccountController::executeExportAccount(const AccountQuery::Wrapper& query) {
//	return nullptr;
//}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> AccountController::executeExportAccount(const AccountQuery::Wrapper& query)
{
	return std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse>();
}
