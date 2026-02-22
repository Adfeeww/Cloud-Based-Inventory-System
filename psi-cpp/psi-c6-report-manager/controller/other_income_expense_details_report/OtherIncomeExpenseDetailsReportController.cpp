#include "stdafx.h"
#include "OtherIncomeExpenseDetailsReportController.h"
#include "../../service/other_income_expense_details_report/OtherIncomeExpenseDetailsReportService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
// FastDFS需要导入的头
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

OtherIncomeExpenseDetailsReportPageVO::Wrapper OtherIncomeExpenseDetailsReportController::execQueryOIEDR(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query)
{
	// 定义一个Service
	OtherIncomeExpenseDetailsReportService service;
	// 查询数据
	auto result = service.listAll(query);
	// 定义返回数据对象，响应结果
	auto pageVO = OtherIncomeExpenseDetailsReportPageVO::createShared();
	//// 参数校验,假设校验的是查询时排序方式不能为空
	//if (!query->sortType)
	//{
	//	pageVO->init(nullptr, RS_PARAMS_INVALID);
	//	return pageVO;
	//}
	pageVO->success(result);
	return pageVO;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> OtherIncomeExpenseDetailsReportController::execQueryOIEDRX(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query)
{
	// 定义一个Service
	OtherIncomeExpenseDetailsReportService service;
	// 查询数据
	auto result = service.listAll(query);

	// 将数据写入到Excel中
	auto buff = ExcelComponent().writeVectorToBuff("ioce",
		[result](ExcelComponent* ex) {
			// 写入表头
			ex->addHeader({
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.type"),//单据类型 0其他收入单 1其他支出单
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.frame"),//所属组织
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.contactUnit"),//往来单位
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.time"),//单据时间
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.number"),//单据编号
				ZH_WORDS_GETTER("other_income_expense_details_report.ioceinfo.iet"),//收支类别 有所有已有的收支类别供选择
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.iceTotal"),//收入
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.oceTotal"),//支出
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.account"),//结算账户
				ZH_WORDS_GETTER("other_income_expense_details_report.ioce.data")//备注信息
				});
			// 写入数据
			int row = 2;
			int col = 1;
			string type0 = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.type0");
			string type1 = ZH_WORDS_GETTER("other_income_expense_details_report.ioce.type1");
			for (auto item : *(result->rows.get())) {
				col = 1;
				if (item->type == "Other Income") ex->setCellValue(row, col++, type0);  //使用中文词典获取 其它收入单
				else ex->setCellValue(row, col++, type1);  //使用中文词典获取中文 其它支出单
				ex->setCellValue(row, col++, item->frame);
				ex->setCellValue(row, col++, item->contactUnit);
				ex->setCellValue(row, col++, item->time);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, item->iet);
				ex->setCellValue(row, col++, std::to_string(item->iceTotal));
				ex->setCellValue(row, col++, std::to_string(item->oceTotal));
				ex->setCellValue(row, col++, item->account);
				ex->setCellValue(row, col, item->data);  //写完整了
				//ex->setCellValue(row, col++, std::to_string(item->age)); // int类型需要转换参考
				ex->setRowProperties(row++);
			}
		});

	// 组装下发数据
	const char* charData = reinterpret_cast<const char*>(buff.data());
	auto fstring = String(charData, buff.size());

	// 测试将报表上传到fastdfs
	ZO_CREATE_DFS_CLIENT_URL(dfs, urlPrefix);
	string filepath = dfs.uploadFile(charData, buff.size(), "xlsx");

	// 打印文件上传成功后的下载地址
	string downloadUrl = urlPrefix + filepath;
	OATPP_LOGD("Multipart", "download url='%s'", downloadUrl.c_str());

	// 创建响应头
	auto response = createResponse(Status::CODE_200, fstring);

	// 设置响应头信息
	std::string filename = "rp-ioce-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	// 响应成功结果
	return response;

	/*auto body = oatpp::String("");

	auto resp = createResponse(oatpp::web::protocol::http::Status::CODE_200, body);

	resp->putHeader("Content-Type", "application/octet-stream");
	resp->putHeader("Content-Disposition", "attachment; filename=\"other_income_expense_details_report.xlsx\"");

	return resp;*/
}
