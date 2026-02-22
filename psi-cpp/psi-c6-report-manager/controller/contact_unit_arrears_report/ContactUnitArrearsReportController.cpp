#include "stdafx.h"
#include "ContactUnitArrearsReportController.h"
#include "../../service/contact_unit_arrears_report/ContactUnitArrearsReportService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
// FastDFS需要导入的头
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

ContactUnitArrearsReportPageVO::Wrapper ContactUnitArrearsReportController::execQueryCUAR(const ContactUnitArrearsReportQuery::Wrapper& query)
{
	// 定义一个Service
	ContactUnitArrearsReportService service;
	// 查询数据
	auto result = service.listAll(query);
	// 定义返回数据对象，响应结果
	auto pageVO = ContactUnitArrearsReportPageVO::createShared();
	//// 参数校验,假设校验的是查询时排序方式不能为空
	//if (!query->cstType)
	//{
	//	pageVO->init(nullptr, RS_PARAMS_INVALID);
	//	return pageVO;
	//}
	pageVO->success(result);
	return pageVO;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> ContactUnitArrearsReportController::execQueryCUARX(const ContactUnitArrearsReportQuery::Wrapper& query)
{
	// 定义一个Service
	ContactUnitArrearsReportService service;
	// 查询数据
	auto result = service.listAll(query);

	// 将数据写入到Excel中
	auto buff = ExcelComponent().writeVectorToBuff("ContactUnitArrearsReport",
		[result](ExcelComponent* ex) {
			// 写入表头
			ex->addHeader({
				ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType"),//单位类型
				ZH_WORDS_GETTER("contact_unit_arrears_report.cs.name"),//单位名称
				ZH_WORDS_GETTER("contact_unit_arrears_report.cs.number"),//单位编号
				ZH_WORDS_GETTER("contact_unit_arrears_report.cs.receivableBal"),//应收款余额
				ZH_WORDS_GETTER("contact_unit_arrears_report.cs.payableBal"),//应付款余额
				ZH_WORDS_GETTER("contact_unit_arrears_report.cs.data")//备注信息
				});
			// 写入数据
			int row = 2;
			int col = 1;
			string contactType0 = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType0");
			string contactType1 = ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType1");
			for (auto item : *(result->rows.get())) {
				col = 1;
				if (item->contactType == "customer") ex->setCellValue(row, col++, contactType0);  //使用中文词典获取 客户
				else ex->setCellValue(row, col++, contactType1);  //使用中文词典获取 供应商
				ex->setCellValue(row, col++, item->name);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, std::to_string(item->receivableBal));
				ex->setCellValue(row, col++, std::to_string(item->payableBal));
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
	std::string filename = "rp-ContactUnitArrearsReport-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	// 响应成功结果
	return response;

	/*auto body = oatpp::String("");

	auto resp = createResponse(oatpp::web::protocol::http::Status::CODE_200, body);

	resp->putHeader("Content-Type", "application/octet-stream");
	resp->putHeader("Content-Disposition", "attachment; filename=\"contact_unit_arrears_report.xlsx\"");

	return resp;*/
}
