#include "stdafx.h"
#include "Account_PartnersController.h"

// 该文件实现 Account_PartnersController 中声明的接口执行函数
Account_PartnersPageJsonVO::Wrapper Account_PartnersController::executeQueryAll(const Account_PartnersQuery::Wrapper& Account_PartnersQuery) {
	return {};
}

//导出接口
std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> Account_PartnersController::executeExportAccount_Partners(const Account_PartnersQuery::Wrapper& query) {
	return nullptr;
}
