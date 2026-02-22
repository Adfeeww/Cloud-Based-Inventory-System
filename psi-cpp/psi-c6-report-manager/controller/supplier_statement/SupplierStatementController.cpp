#include "stdafx.h"
#include "SupplierStatementController.h"
#include "service/supplier_statement/SupplierStatementService.h"
#include "SimpleDateTimeFormat.h"
#include "ExcelComponent.h"
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

SupplierStatementPageJsonVO::Wrapper SupplierStatementController::execQuerySupplierStatement(const SupplierStatementQuery::Wrapper& query)
{
	// 定义返回数据对象
	auto jvo = SupplierStatementPageJsonVO::createShared();

	// 参数校验
	// 供应商（必填）、明细状态（必填）、单据开始日期、单据结束日期

	// 非空校验
	if (!query->supplier || query->type == nullptr ) // !query->type会触发type=false的情况
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	// 有效值校验
	/*if (query->supplier->empty() || (query->startTime.getValue("") && query->endTime.getValue("") && (query->startTime.getValue("") > query->endTime.getValue(""))))
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}*/

	// 查询数据
	SupplierStatementService service;
	auto result = service.listWithPage(query);
	jvo->success(result);
	return jvo;

}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> SupplierStatementController::execExportSupplierStatement(const SupplierStatementQuery::Wrapper& query)
{
	// 不需要参数校验，查询的时候已经校验过了

	// 定义一个Service
	SupplierStatementService service;
	// 查询数据
	auto result = service.listWithPage(query);

	// 将数据写入到Excel中
	std::vector<uint8_t> buff;
	if(query->type) //显示明细 //query不能放在lamda中
	{
		buff = ExcelComponent().writeVectorToBuff("supplier_statement",
			[result](ExcelComponent* ex) {
				// 写入表头
				ex->addHeader({
					 ZH_WORDS_GETTER("supplier_statement.statement.bill"),
					 ZH_WORDS_GETTER("supplier_statement.statement.frame"),
					 ZH_WORDS_GETTER("supplier_statement.statement.time"),
					 ZH_WORDS_GETTER("supplier_statement.statement.number"),
					 ZH_WORDS_GETTER("supplier_statement.detail.name"),
					 ZH_WORDS_GETTER("supplier_statement.detail.attr"),
					 ZH_WORDS_GETTER("supplier_statement.detail.unit"),
					 ZH_WORDS_GETTER("supplier_statement.detail.price"),
					 ZH_WORDS_GETTER("supplier_statement.detail.nums"),
					 ZH_WORDS_GETTER("supplier_statement.detail.dsc"),
					 ZH_WORDS_GETTER("supplier_statement.detail.total"),
					 ZH_WORDS_GETTER("supplier_statement.detail.tat"),
					 ZH_WORDS_GETTER("supplier_statement.detail.tpt"),
					 ZH_WORDS_GETTER("supplier_statement.statement.total"),
					 ZH_WORDS_GETTER("supplier_statement.statement.discount"),
					 ZH_WORDS_GETTER("supplier_statement.statement.actual"),
					 ZH_WORDS_GETTER("supplier_statement.statement.money"),
					 ZH_WORDS_GETTER("supplier_statement.statement.balance"),
					 ZH_WORDS_GETTER("supplier_statement.statement.data")
					});
				// 写入数据
				int row = 2;
				int prevRow = 2;
				int col = 1;
				int prevCol = 1;
				bool isFront = 1;
				for (auto item : *(result->rows.get())) {
					if (row==2)
					{
						ex->setCellValue(row, 1, item->bill);
						ex->setCellValue(row, 18, std::to_string(item->balance));
						ex->setRowProperties(row++);
						continue;
					}
					col = 1;
					prevRow = row;
					ex->setCellValue(row, col++, item->bill);
					ex->setCellValue(row, col++, item->frame);
					ex->setCellValue(row, col++, item->time);
					ex->setCellValue(row, col++, item->number);
					ex->setRowProperties(row++);
					prevCol = col;
					for (auto detail : *(item->details.get())) {
						col = prevCol;
						ex->setCellValue(row, col++, detail->name);
						ex->setCellValue(row, col++, detail->attr);
						ex->setCellValue(row, col++, detail->unit);
						ex->setCellValue(row, col++, std::to_string(detail->price));
						ex->setCellValue(row, col++, std::to_string(detail->nums));
						ex->setCellValue(row, col++, std::to_string(detail->dsc));
						ex->setCellValue(row, col++, std::to_string(detail->total));
						ex->setCellValue(row, col++, std::to_string(detail->tat));
						ex->setCellValue(row, col++, std::to_string(detail->tpt));
						ex->setRowProperties(row++);
					}
					ex->setCellValue(prevRow, col++, std::to_string(item->total));
					ex->setCellValue(prevRow, col++, std::to_string(item->discount));
					ex->setCellValue(prevRow, col++, std::to_string(item->actual));
					ex->setCellValue(prevRow, col++, std::to_string(item->money));
					ex->setCellValue(prevRow, col++, std::to_string(item->balance));
					ex->setCellValue(prevRow, col, item->data); 
				}
			});
	}
	else // 隐藏明细
	{
		buff = ExcelComponent().writeVectorToBuff("supplier_statement",
			[result](ExcelComponent* ex) {
				// 写入表头
				ex->addHeader({
					 ZH_WORDS_GETTER("supplier_statement.statement.bill"),
					 ZH_WORDS_GETTER("supplier_statement.statement.frame"),
					 ZH_WORDS_GETTER("supplier_statement.statement.time"),
					 ZH_WORDS_GETTER("supplier_statement.statement.number"),
					 ZH_WORDS_GETTER("supplier_statement.statement.total"),
					 ZH_WORDS_GETTER("supplier_statement.statement.discount"),
					 ZH_WORDS_GETTER("supplier_statement.statement.actual"),
					 ZH_WORDS_GETTER("supplier_statement.statement.money"),
					 ZH_WORDS_GETTER("supplier_statement.statement.balance"),
					 ZH_WORDS_GETTER("supplier_statement.statement.data")
					});
				// 写入数据
				int row = 2;
				int col = 1;
				for (auto item : *(result->rows.get())) {
					if (row == 2)
					{
						ex->setCellValue(row, 1, item->bill);
						ex->setCellValue(row, 9, std::to_string(item->balance));
						ex->setRowProperties(row++);
						continue;
					}
					col = 1;
					ex->setCellValue(row, col++, item->bill);
					ex->setCellValue(row, col++, item->frame);
					ex->setCellValue(row, col++, item->time);
					ex->setCellValue(row, col++, item->number);
					ex->setCellValue(row, col++, std::to_string(item->total));
					ex->setCellValue(row, col++, std::to_string(item->discount));
					ex->setCellValue(row, col++, std::to_string(item->actual));
					ex->setCellValue(row, col++, std::to_string(item->money));
					ex->setCellValue(row, col++, std::to_string(item->balance));
					ex->setCellValue(row, col++, item->data);
					ex->setRowProperties(row++);
				}
			});
	}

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
	std::string filename = "rp-supplier_statement-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	// 响应成功结果
	return response;
	return {};
}
