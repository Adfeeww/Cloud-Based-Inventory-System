#include "stdafx.h"
#include "SalesReceiptsTableController.h"
#include "service/sales_receipts_table/SalesReceiptsTableService.h"
#include "SimpleDateTimeFormat.h"
#include "ExcelComponent.h"
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

SalesReceiptsTablePageJsonVO::Wrapper SalesReceiptsTableController::execQuerySalesReceiptsTable(const SalesReceiptsTableQuery::Wrapper& query)
{
	// 定义返回数据对象
	auto jvo = SalesReceiptsTablePageJsonVO::createShared();

	// 参数校验
	// 客户、单据编号、单据开始日期、单据结束日期、核销状态、单据类型
	
	// 非空校验-无
	
	// 合法性校验
	// 检查日期start<end、核销状态（0:未核销, 1:部分核销, 2:已核销）
	/*if ((query->startTime.getValue("") && query->endTime.getValue("") && (query->startTime.getValue("") > query->endTime.getValue(""))) || nucleus < 0 || nucleus > 2 )
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}*/

	// 定义一个Service
	SalesReceiptsTableService service;
	// 查询数据
	auto result = service.listWithPage(query);
	// 响应结果
	jvo->success(result);
	return jvo;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> SalesReceiptsTableController::execExportSalesReceiptsTable(const SalesReceiptsTableQuery::Wrapper& query)
{
	// 定义一个Service
	SalesReceiptsTableService service;
	// 查询数据
	auto result = service.listWithPage(query);

	// 将数据写入到Excel中
	auto buff = ExcelComponent().writeVectorToBuff("sales_receipts_table",
		[result](ExcelComponent* ex) {
			// 写入表头
			ex->addHeader({
				ZH_WORDS_GETTER("sales_receipts_table.field.type"),
				ZH_WORDS_GETTER("sales_receipts_table.field.frame"),
				ZH_WORDS_GETTER("sales_receipts_table.field.customer"),
				ZH_WORDS_GETTER("sales_receipts_table.field.time"),
				ZH_WORDS_GETTER("sales_receipts_table.field.number"),
				ZH_WORDS_GETTER("sales_receipts_table.field.total"),
				ZH_WORDS_GETTER("sales_receipts_table.field.actual"),
				ZH_WORDS_GETTER("sales_receipts_table.field.money"),
				ZH_WORDS_GETTER("sales_receipts_table.field.balance"),
				ZH_WORDS_GETTER("sales_receipts_table.field.rate"),
				ZH_WORDS_GETTER("sales_receipts_table.field.nucleus"),
				ZH_WORDS_GETTER("sales_receipts_table.field.data")
				});
			// 写入数据
			int row = 2;
			int col = 1;
			for (auto item : *(result->rows.get())) {
				col = 1;
				ex->setCellValue(row, col++, item->type);
				ex->setCellValue(row, col++, item->frame);
				ex->setCellValue(row, col++, item->customer);
				ex->setCellValue(row, col++, item->time);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, std::to_string(item->total));
				ex->setCellValue(row, col++, std::to_string(item->actual));
				ex->setCellValue(row, col++, std::to_string(item->money));
				ex->setCellValue(row, col++, std::to_string(item->balance));
				ex->setCellValue(row, col++, std::to_string(item->rate));
				ex->setCellValue(row, col++, item->nucleus);
				ex->setCellValue(row, col, item->data);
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
	std::string filename = "rp-sales_receipts_table-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	// 响应成功结果
	return response;
	
	return {};
}
