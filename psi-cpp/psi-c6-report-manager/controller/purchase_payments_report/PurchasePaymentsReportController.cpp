#include "stdafx.h"
#include "service/purchase_payments_report/PurchasePaymentsReportService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"

//FastDFS
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"
#include "PurchasePaymentsReportController.h"


// 查询接口
PurchasePaymentsReportPageVO::Wrapper PurchasePaymentsReportController::execQueryPPR(const PurchasePaymentsReportQuery::Wrapper& query)
{
	auto pageVo = PurchasePaymentsReportPageVO::createShared();

	// 非空校验
	if (query->end_date || query->start_date)
	{
		pageVo->init(nullptr, RS_PARAMS_INVALID);
		return pageVo;
	}

    try {
        // 调用 Service 层查询数据
		PurchasePaymentsReportService service;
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
std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> PurchasePaymentsReportController::execQueryPPRX(const PurchasePaymentsReportQuery::Wrapper& query)
{
	PurchasePaymentsReportService service;
	auto result = service.listAll(query);
	auto buff = ExcelComponent().writeVectorToBuff("purchase_payments_report",
		[result](ExcelComponent* ex) {
			// 添加表头
			ex->addHeader({
				ZH_WORDS_GETTER("purchase_payments_report.field.id"),
				ZH_WORDS_GETTER("purchase_payments_report.field.bill_type"),
				ZH_WORDS_GETTER("purchase_payments_report.field.frame"),
				ZH_WORDS_GETTER("purchase_payments_report.field.associated_companies"),
				ZH_WORDS_GETTER("purchase_payments_report.field.time"),
				ZH_WORDS_GETTER("purchase_payments_report.field.number"),
				ZH_WORDS_GETTER("purchase_payments_report.field.goods"),
				ZH_WORDS_GETTER("purchase_payments_report.field.attr"),
				ZH_WORDS_GETTER("purchase_payments_report.field.warehouse"),
				ZH_WORDS_GETTER("purchase_payments_report.field.unit"),

				// 入库
				ZH_WORDS_GETTER("goods_summary_report.field.stock_receipt") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.stock_receipt") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.stock_receipt") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.bct"),

				// 出库
				ZH_WORDS_GETTER("goods_summary_report.field.stock_issue") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.stock_issue") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.stock_issue") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.bct"),

				// 汇总
				ZH_WORDS_GETTER("goods_summary_report.field.summary") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.summary") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.summary") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.point.bct")
				});

			int row = 2;
			int col = 1;
			// 填充表数据
			for (const auto& item : *(result->rows.get())) {
				col = 1;
				// 基本信息
				ex->setCellValue(row, col++, item->id);
				ex->setCellValue(row, col++, item->bill_type);
				ex->setCellValue(row, col++, item->frame);
				ex->setCellValue(row, col++, item->associated_companies);
				ex->setCellValue(row, col++, item->time);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, item->goods);
				ex->setCellValue(row, col++, item->attr);
				ex->setCellValue(row, col++, item->warehouse);
				ex->setCellValue(row, col++, item->unit);

				// 入库
				if (item->stock_receipt) {
					ex->setCellValue(row, col++, std::to_string(item->stock_receipt->cost));
					ex->setCellValue(row, col++, std::to_string(item->stock_receipt->quantity));
					ex->setCellValue(row, col++, std::to_string(item->stock_receipt->tatal_cost));
				}
				else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 出库
				if (item->stock_issue) {
					ex->setCellValue(row, col++, std::to_string(item->stock_issue->cost));
					ex->setCellValue(row, col++, std::to_string(item->stock_issue->quantity));
					ex->setCellValue(row, col++, std::to_string(item->stock_issue->tatal_cost));
				}
				else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 汇总
				if (item->summary) {
					ex->setCellValue(row, col++, std::to_string(item->summary->cost));
					ex->setCellValue(row, col++, std::to_string(item->summary->quantity));
					ex->setCellValue(row, col++, std::to_string(item->summary->tatal_cost));
				}
				else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}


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
	std::string filename = "purchase_payments_report.xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	return response;
}