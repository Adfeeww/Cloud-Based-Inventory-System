
#include "stdafx.h"
#include "ApiHelper.h"
#include "ExcelComponent.h"
#include "GoodsSummaryReport.h"
#include "../../service/goods_summary_report/GoodsSummaryReportService.h"

GoodsSummaryReportJsonVO::Wrapper GoodsSummaryReport::execGoodsSummaryReportQuery(const GoodsSummaryReportQuery::Wrapper& query)
{
	auto jvo = GoodsSummaryReportJsonVO::createShared();
	if (!query->pageIndex || !query->pageSize) {
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	GoodsSummaryReportService service;
	auto dto = service.listAll(query);
	jvo->success(dto);
	return jvo;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> GoodsSummaryReport::execExportGoodsSummaryReportQuery(const GoodsSummaryReportQuery::Wrapper& query)
{
	GoodsSummaryReportService service;
	auto result = service.listAll(query);
	auto buff = ExcelComponent().writeVectorToBuff("goods_summary_report",
		[result](ExcelComponent* ex) {
			// 添加表头
			ex->addHeader({
				ZH_WORDS_GETTER("goods_summary_report.field.name"),
				ZH_WORDS_GETTER("goods_summary_report.field.warehouse"),
				ZH_WORDS_GETTER("goods_summary_report.field.number"),
				ZH_WORDS_GETTER("goods_summary_report.field.spec"),
				ZH_WORDS_GETTER("goods_summary_report.field.unit"),

				// 汇总数据
				ZH_WORDS_GETTER("goods_summary_report.field.sum") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.sum") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.sum") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 期初数据
				ZH_WORDS_GETTER("goods_summary_report.field.state") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.state") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.state") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 采购数据
				ZH_WORDS_GETTER("goods_summary_report.field.buy") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.buy") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.buy") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 采购退货数据
				ZH_WORDS_GETTER("goods_summary_report.field.bre") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.bre") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.bre") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 销售数据
				ZH_WORDS_GETTER("goods_summary_report.field.sell") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.sell") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.sell") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 销售退货数据
				ZH_WORDS_GETTER("goods_summary_report.field.sre") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.sre") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.sre") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 调拨-出数据
				ZH_WORDS_GETTER("goods_summary_report.field.swapOut") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.swapOut") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.swapOut") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 调拨-入数据
				ZH_WORDS_GETTER("goods_summary_report.field.swapEnter") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.swapEnter") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.swapEnter") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 其它入库数据
				ZH_WORDS_GETTER("goods_summary_report.field.entry") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.entry") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.entry") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct"),

				// 其它出库数据
				ZH_WORDS_GETTER("goods_summary_report.field.extry") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uct"),
				ZH_WORDS_GETTER("goods_summary_report.field.extry") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.uns"),
				ZH_WORDS_GETTER("goods_summary_report.field.extry") + "-" + ZH_WORDS_GETTER("goods_summary_report.field.balance.bct")
				});

			int row = 2;
			int col = 1;
			// 填充表数据
			for (auto item : *(result->rows.get())) {
				col = 1;
				// 基本商品信息
				ex->setCellValue(row, col++, item->name);
				ex->setCellValue(row, col++, item->warehouse);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, item->spec);
				ex->setCellValue(row, col++, item->unit);

				// 汇总数据
				if (item->sum) {
					ex->setCellValue(row, col++, std::to_string(item->sum->uct));
					ex->setCellValue(row, col++, std::to_string(item->sum->uns));
					ex->setCellValue(row, col++, std::to_string(item->sum->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 期初数据
				if (item->state) {
					ex->setCellValue(row, col++, std::to_string(item->state->uct));
					ex->setCellValue(row, col++, std::to_string(item->state->uns));
					ex->setCellValue(row, col++, std::to_string(item->state->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 采购数据
				if (item->buy) {
					ex->setCellValue(row, col++, std::to_string(item->buy->uct));
					ex->setCellValue(row, col++, std::to_string(item->buy->uns));
					ex->setCellValue(row, col++, std::to_string(item->buy->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 采购退货数据
				if (item->bre) {
					ex->setCellValue(row, col++, std::to_string(item->bre->uct));
					ex->setCellValue(row, col++, std::to_string(item->bre->uns));
					ex->setCellValue(row, col++, std::to_string(item->bre->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 销售数据
				if (item->sell) {
					ex->setCellValue(row, col++, std::to_string(item->sell->uct));
					ex->setCellValue(row, col++, std::to_string(item->sell->uns));
					ex->setCellValue(row, col++, std::to_string(item->sell->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 销售退货数据
				if (item->sre) {
					ex->setCellValue(row, col++, std::to_string(item->sre->uct));
					ex->setCellValue(row, col++, std::to_string(item->sre->uns));
					ex->setCellValue(row, col++, std::to_string(item->sre->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 调拨-出数据
				if (item->swapOut) {
					ex->setCellValue(row, col++, std::to_string(item->swapOut->uct));
					ex->setCellValue(row, col++, std::to_string(item->swapOut->uns));
					ex->setCellValue(row, col++, std::to_string(item->swapOut->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 调拨-入数据
				if (item->swapEnter) {
					ex->setCellValue(row, col++, std::to_string(item->swapEnter->uct));
					ex->setCellValue(row, col++, std::to_string(item->swapEnter->uns));
					ex->setCellValue(row, col++, std::to_string(item->swapEnter->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 其它入库数据
				if (item->entry) {
					ex->setCellValue(row, col++, std::to_string(item->entry->uct));
					ex->setCellValue(row, col++, std::to_string(item->entry->uns));
					ex->setCellValue(row, col++, std::to_string(item->entry->bct));
				} else {
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
					ex->setCellValue(row, col++, "0");
				}

				// 其它出库数据
				if (item->extry) {
					ex->setCellValue(row, col++, std::to_string(item->extry->uct));
					ex->setCellValue(row, col++, std::to_string(item->extry->uns));
					ex->setCellValue(row, col++, std::to_string(item->extry->bct));
				} else {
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

	// 构建响应头
	auto response = createResponse(Status::CODE_200, fstring);

	// 设置响应头信息
	std::string filename = "goods_summary_report.xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	return response;
}