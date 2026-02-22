#include "stdafx.h"
#include "ProcurementRankingReportController.h"
#include "service/procurement_ranking_report/ProcurementRankingReportService.h"
#include"ApiHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
ProcurementRankingPageJsonVO::Wrapper ProcurementRankingReportController::execQueryProcurementRanking(const ProcurementRankingQuery::Wrapper& query)
{

	ProcurementRankingService service;
	auto result = service.listAll(query);
	auto jvo = ProcurementRankingPageJsonVO::createShared();
	jvo->success(result);
	return jvo;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> ProcurementRankingReportController::execExportProcurementRanking(const ProcurementRankingQuery::Wrapper& query)
{
	ProcurementRankingService service;
	auto result = service.listAll(query);
	// 写入Excel文件
	auto buff = ExcelComponent().writeVectorToBuff("procurement-ranking-report",
		[result](ExcelComponent* ex) {
			// 写入表头
			ex->addHeader({
				ZH_WORDS_GETTER("procurement_ranking.field.name"),
				ZH_WORDS_GETTER("procurement_ranking.field.attr"),
				ZH_WORDS_GETTER("procurement_ranking.field.number"),
				ZH_WORDS_GETTER("procurement_ranking.field.spec"),
				ZH_WORDS_GETTER("procurement_ranking.field.unit"),
				ZH_WORDS_GETTER("procurement_ranking.field.nums"),
				ZH_WORDS_GETTER("procurement_ranking.field.dsc"),
				ZH_WORDS_GETTER("procurement_ranking.field.tat"),
				ZH_WORDS_GETTER("procurement_ranking.field.tpt"),
				ZH_WORDS_GETTER("procurement_ranking.field.uct"),
				ZH_WORDS_GETTER("procurement_ranking.field.bct"),
				});
			// 写入数据
			int row = 2;
			int col = 1;
			for (auto item : *(result->rows.get())) {
				col = 1;
				ex->setCellValue(row, col++, item->name);
				ex->setCellValue(row, col++, item->attr);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, item->spec);
				ex->setCellValue(row, col++, item->unit);
				ex->setCellValue(row, col++, std::to_string(item->nums));
				ex->setCellValue(row, col++, std::to_string(item->dsc));
				ex->setCellValue(row, col++, std::to_string(item->tat));
				ex->setCellValue(row, col++, std::to_string(item->tpt));
				ex->setCellValue(row, col++, std::to_string(item->uct));
				ex->setCellValue(row, col++, std::to_string(item->bct));

				ex->setRowProperties(row++);
			}
		});
	// 封装文件内容
	const char* charData = reinterpret_cast<const char*>(buff.data());
	auto fstring = String(charData, buff.size());
	// 设置响应头
	auto response = createResponse(Status::CODE_200, fstring);
	std::string filename = "rp-procurement-ranking-report-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	return response;
}
