
#include "stdafx.h"
#include "service/procurement_detail_report/ProcurementDetailReportService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
//FastDFS
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"
#include "ProcurementDetailReportController.h"

//查询接口
ProcurementDetailReportPageVO::Wrapper ProcurementDetailReportController::execQuerySDR(const ProcurementDetailReportQuery::Wrapper& query)
{
	auto jvo = ProcurementDetailReportPageVO::createShared();

	//非空校验
	if (query->endDate || query->startDate)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	ProcurementDetailReportService service;

	auto result = service.listAll(query);

	jvo->success(result);

	return jvo;
}
//导出接口
std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> ProcurementDetailReportController::execQuerySDRX(const ProcurementDetailReportQuery::Wrapper& query)
{
	//定义一个Service
	ProcurementDetailReportService service;

	//查询数据
	auto result = service.listAll(query);

	//将数据写入excel中
	auto buff = ExcelComponent().writeVectorToBuff(
		"procurement_detail_report",
		[result](ExcelComponent* ex)
		{
			ex->addHeader({
				ZH_WORDS_GETTER("sales_detail_repory.field.id"),
				ZH_WORDS_GETTER("sales_detail_repory.field.bill_type"),
				ZH_WORDS_GETTER("sales_detail_repory.field.frame"),
				ZH_WORDS_GETTER("sales_detail_repory.field.customer"),
				ZH_WORDS_GETTER("sales_detail_repory.field.time"),
				ZH_WORDS_GETTER("sales_detail_repory.field.number"),
				ZH_WORDS_GETTER("sales_detail_repory.field.goods"),
				ZH_WORDS_GETTER("sales_detail_repory.field.attr"),
				ZH_WORDS_GETTER("sales_detail_repory.field.warehouse"),
				ZH_WORDS_GETTER("sales_detail_repory.field.unit"),
				ZH_WORDS_GETTER("sales_detail_repory.field.price"),
				ZH_WORDS_GETTER("sales_detail_repory.field.nums"),
				ZH_WORDS_GETTER("sales_detail_repory.field.dsc"),
				ZH_WORDS_GETTER("sales_detail_repory.field.total"),
				ZH_WORDS_GETTER("sales_detail_repory.field.tat"),
				ZH_WORDS_GETTER("sales_detail_repory.field.tpt"),
				ZH_WORDS_GETTER("sales_detail_repory.field.data")
				});

			//写入数据
			int row = 2;
			int col = 1;
			for (auto item : *(result->rows.get()))
			{
				col = 1;
				ex->setCellValue(row, col++, item->id);
				ex->setCellValue(row, col++, item->billType);
				ex->setCellValue(row, col++, item->frame);
				ex->setCellValue(row, col++, item->customer);
				ex->setCellValue(row, col++, SimpleDateTimeFormat::format(item->time));
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, item->goods);
				ex->setCellValue(row, col++, item->attr);
				ex->setCellValue(row, col++, item->warehouse);
				ex->setCellValue(row, col++, item->unit);
				ex->setCellValue(row, col++, std::to_string(item->price));
				ex->setCellValue(row, col++, std::to_string(item->nums));
				ex->setCellValue(row, col++, std::to_string(item->dsc));
				ex->setCellValue(row, col++, std::to_string(item->total));
				ex->setCellValue(row, col++, std::to_string(item->tat));
				ex->setCellValue(row, col++, std::to_string(item->tpt));
				ex->setCellValue(row, col++, item->datas);
				ex->setRowProperties(row++);
			}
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
	std::string filename = "rp-procurement_detail_report-" + SimpleDateTimeFormat::format() + ".xlsx";
	/*std::string filename = "E://MyTest.xlsx";*/
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
	return response;
}
