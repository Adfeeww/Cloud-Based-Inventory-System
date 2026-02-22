#include "stdafx.h"
#include "service/sales_income_statement/SalesIncomeStatementService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
//FastDFS
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"
#include "SalesIncomeStatementController.h"

//查询接口
SalesIncomeStatementPageVO::Wrapper SalesIncomeStatementController::execQuerySDR(const SalesIncomeStatementQuery::Wrapper& query)
{
	auto jvo = SalesIncomeStatementPageVO::createShared();

	//非空校验
	if (query->end_date || query->start_date)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	SalesIncomeStatementService service;

	auto result = service.listAll(query);

	jvo->success(result);

	return jvo;
}
//导出接口
std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> SalesIncomeStatementController::execQuerySDRX(const SalesIncomeStatementQuery::Wrapper& query)
{
	//定义一个Service
	SalesIncomeStatementService service;

	//查询数据
	auto result = service.listAll(query);

	//将数据写入excel中
	auto buff = ExcelComponent().writeVectorToBuff(
		"sales_income_statement",
		[result](ExcelComponent* ex)
		{
			ex->addHeader({
				ZH_WORDS_GETTER("sales_income_statement.field.bill_type"),
				ZH_WORDS_GETTER("sales_income_statement.field.belonging_organization"),
				ZH_WORDS_GETTER("sales_income_statement.field.customer"),
				ZH_WORDS_GETTER("sales_income_statement.field.bill_time"),
				ZH_WORDS_GETTER("sales_income_statement.field.bill_number"),
				ZH_WORDS_GETTER("sales_income_statement.field.bill_amount"),
				ZH_WORDS_GETTER("sales_income_statement.field.discount_amount"),
				ZH_WORDS_GETTER("sales_income_statement.field.actual_amount"),
				ZH_WORDS_GETTER("sales_income_statement.field.cost"),
				ZH_WORDS_GETTER("sales_income_statement.field.gross_profit"),
				ZH_WORDS_GETTER("sales_income_statement.field.gross_profit_margin"),
				ZH_WORDS_GETTER("sales_income_statement.field.bill_fee"),
				ZH_WORDS_GETTER("sales_income_statement.field.net_profit"),
				ZH_WORDS_GETTER("sales_income_statement.field.net_profit_margin"),
				ZH_WORDS_GETTER("sales_income_statement.field.write_off_amount"),
				ZH_WORDS_GETTER("sales_income_statement.field.write_off_status"),
				ZH_WORDS_GETTER("sales_income_statement.field.bill_preparer"),
				ZH_WORDS_GETTER("sales_income_statement.field.relevant_personnel"),
				ZH_WORDS_GETTER("sales_income_statement.field.remark_information")
				});

			//写入数据
			int row = 2;
			int col = 1;
			for (auto item : *(result->rows.get()))
			{
				col = 1;
				ex->setCellValue(row, col++, item->bill_type);
				ex->setCellValue(row, col++, item->belonging_organization);
				ex->setCellValue(row, col++, item->customer);
				ex->setCellValue(row, col++, SimpleDateTimeFormat::format(item->bill_time));
				ex->setCellValue(row, col++, item->bill_number);
				ex->setCellValue(row, col++, std::to_string(item->bill_amount));
				ex->setCellValue(row, col++, std::to_string(item->discount_amount));
				ex->setCellValue(row, col++, std::to_string(item->actual_amount));
				ex->setCellValue(row, col++, std::to_string(item->cost));
				ex->setCellValue(row, col++, std::to_string(item->gross_profit));
				ex->setCellValue(row, col++, std::to_string(item->gross_profit_margin));
				ex->setCellValue(row, col++, std::to_string(item->bill_fee));
				ex->setCellValue(row, col++, std::to_string(item->net_profit));
				ex->setCellValue(row, col++, std::to_string(item->net_profit_margin));
				ex->setCellValue(row, col++, std::to_string(item->write_off_amount));
				ex->setCellValue(row, col++, item->write_off_status);
				ex->setCellValue(row, col++, item->bill_preparer);
				ex->setCellValue(row, col++, item->relevant_personnel);
				ex->setCellValue(row, col++, item->remark_information);
				ex->setRowProperties(row++);
			}// ex->setCellValue(row, col++, std::to_string(item->price));
		});
	//组装下发数据
	const char* charData = reinterpret_cast<const char*>(buff.data());
	auto fstring = String(charData, buff.size());

	//测试将报表上传到fastdfs
	ZO_CREATE_DFS_CLIENT_URL(dfs, urlPrefix);
	string filepath = dfs.uploadFile(charData, buff.size(), "xlsx");
	string downloadUrl = urlPrefix + filepath;
	OATPP_LOGD("Multipart", "download url='%s'", downloadUrl.c_str());

	//创建响应头
	auto response = createResponse(Status::CODE_200, fstring);
	std::string filename = "rp-sales_income_statement-" + SimpleDateTimeFormat::format() + ".xlsx";
	/*std::string filename = "E://MyTest.xlsx";*/
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
	return response;
}