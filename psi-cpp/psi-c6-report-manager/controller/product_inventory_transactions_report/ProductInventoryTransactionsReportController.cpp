#include "ProductInventoryTransactionsReportController.h"
#include <service/product_inventory_transactions_report/ProductInventoryTransactionsReportService.h>
#include "SimpleDateTimeFormat.h"
#include "ExcelComponent.h"
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

// 查询接口
ProductInventoryTransactionsReportPageVO::Wrapper ProductInventoryTransactionsReportController::execQueryPITR(const ProductInventoryTransactionsReportQuery::Wrapper& query)
{
	auto pageVo = ProductInventoryTransactionsReportPageVO::createShared();

	// 非空校验
	if (query->end_date || query->start_date)
	{
		pageVo->init(nullptr, RS_PARAMS_INVALID);
		return pageVo;
	}

	try {
		// 调用 Service 层查询数据
		ProductInventoryTransactionsReportService service;
		auto pageDTO = service.listAll(query);

		// 将 Service 返回的 PageDTO 转换为 VO
		pageVo->init(pageDTO, RS_SUCCESS);

		return pageVo;
	}
	catch (const std::exception& e) {
		// 异常处理：使用 RS_SERVER_ERROR 表示服务器内部错误
		pageVo->init(nullptr, RS_SERVER_ERROR);
		return pageVo;
	}
}
// 导出接口
std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> ProductInventoryTransactionsReportController::execQueryPITRX(const ProductInventoryTransactionsReportQuery::Wrapper& query)
{
	ProductInventoryTransactionsReportService service;
	auto result = service.listAll(query);
	auto buff = ExcelComponent().writeVectorToBuff("purchase_payments_report",
		[result](ExcelComponent* ex) {
			// 添加表头
			ex->addHeader({
				ZH_WORDS_GETTER("purchase_payments_report.field.bill_type"),
				ZH_WORDS_GETTER("purchase_payments_report.field.frame"),
				ZH_WORDS_GETTER("purchase_payments_report.field.seller"),
				ZH_WORDS_GETTER("purchase_payments_report.field.time"),
				ZH_WORDS_GETTER("purchase_payments_report.field.number"),
				ZH_WORDS_GETTER("purchase_payments_report.field.amount_documents"),
				ZH_WORDS_GETTER("purchase_payments_report.field.actual_amount"),
				ZH_WORDS_GETTER("purchase_payments_report.field.bill_document"),
				ZH_WORDS_GETTER("purchase_payments_report.field.amount_payable"),
				ZH_WORDS_GETTER("purchase_payments_report.field.rate_payment"),
				ZH_WORDS_GETTER("purchase_payments_report.field.verification_status"),
				ZH_WORDS_GETTER("purchase_payments_report.field.data")
				});

			int row = 2;
			int col = 1;
			// 填充表数据
			for (auto item : *(result->rows.get())) {
				col = 1;
				// 基本信息
				ex->setCellValue(row, col++, item->bill_type);
				ex->setCellValue(row, col++, item->frame);
				ex->setCellValue(row, col++, item->seller);
				ex->setCellValue(row, col++, item->time);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, std::to_string(item->amount_documents));
				ex->setCellValue(row, col++, std::to_string(item->actual_amount));
				ex->setCellValue(row, col++, std::to_string(item->bill_document));
				ex->setCellValue(row, col++, std::to_string(item->amount_payable));
				ex->setCellValue(row, col++, std::to_string(item->rate_payment));
				ex->setCellValue(row, col++, item->verification_status);
				ex->setCellValue(row, col++, item->data);
				ex->setRowProperties(row++);
			}
		}
	);
	const char* charData = reinterpret_cast<const char*>(buff.data());
	auto fstring = String(charData, buff.size());

	// 测试将报表上传到fastdfs
	ZO_CREATE_DFS_CLIENT_URL(dfs, urlPrefix);
	string filepath = dfs.uploadFile(charData, buff.size(), "xlsx");
	// 打印文件上传成功后的下载地址
	string downloadUrl = urlPrefix + filepath;
	OATPP_LOGD("Multipart", "download url='%s'", downloadUrl.c_str());

	// 构建响应头
	auto response = createResponse(Status::CODE_200, fstring);

	// 设置响应头信息
	std::string filename = "product_inventory_transactions_report.xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	return response;
}