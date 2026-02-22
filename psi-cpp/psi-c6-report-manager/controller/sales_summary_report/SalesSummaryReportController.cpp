#include "stdafx.h"
#include "SalesSummaryReportController.h"
#include "../../service/sales_summary_report/SalesSummaryReportService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
// FastDFS需要导入的头
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

//如果参数合法，返回分页查询的vo，否则返回上传参数异常
SalesSummaryReportPageVO::Wrapper SalesSummaryReportController::execQuerySSR(const SalesSummaryReportQuery::Wrapper& query){
	auto jvo = SalesSummaryReportPageVO::createShared();
	// 参数校验
	// 非空校验
	int i = query->according;
	std::cout << "查询的according字段为" << i << std::endl;
	if (i < 0 || i>3)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	// 定义一个Service
	SalesSummaryReportService service;
	// 查询数据
	auto result = service.listAll(query);
	// 响应结果

	//std::cout << "通过参数校验" << std::endl;
	jvo->success(result);
	return jvo;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> SalesSummaryReportController::execQuerySSRX(const SalesSummaryReportQuery::Wrapper& query)
{
	auto body = oatpp::String("");

	auto resp = createResponse(oatpp::web::protocol::http::Status::CODE_200, body);

	resp->putHeader("Content-Type", "application/octet-stream");
	resp->putHeader("Content-Disposition", "attachment; filename=\"sales_summary_report.xlsx\"");

	return resp;
}
