#include "stdafx.h"
#include "ProcurementOrderTrackingController.h"
#include "ApiHelper.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "service/procurement_order_tracking/ProcurementOrderTrackingService.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"

ProcurementOrderTrackingPageJsonVO::Wrapper ProcurementOrderTrackingController::execQueryProcurementOrderTracking(const ProcurementOrderTrackingQuery::Wrapper& query)
{
    // 构建返回对象
	auto pageVO = ProcurementOrderTrackingPageJsonVO::createShared();

	// 参数验证
	if (query->pageIndex <= 0 || query->pageSize <= 0 || query->pageSize > 1000)
	{
		pageVO->init(nullptr, RS_PARAMS_INVALID);
		return pageVO;
	}

	// 创建服务实例
	ProcurementOrderTrackingService service;
	auto result = service.listAll(query);
	// 返回结果
	pageVO->success(result);
	return pageVO;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> ProcurementOrderTrackingController::execExportProcurementOrderTracking(const ProcurementOrderTrackingQuery::Wrapper& query)
{
	// 创建服务实例
	ProcurementOrderTrackingService service;
	auto result = service.listAll(query);

	// 写入Excel文件
	auto buff = ExcelComponent().writeVectorToBuff("procurement-order-tracking",
		[result](ExcelComponent* ex) {
			// 写入表头
			ex->addHeader({
				ZH_WORDS_GETTER("procurement_tracking.field.frame"),
				ZH_WORDS_GETTER("procurement_tracking.field.supplier"),
				ZH_WORDS_GETTER("procurement_tracking.field.time"),
				ZH_WORDS_GETTER("procurement_tracking.field.number"),
				ZH_WORDS_GETTER("procurement_tracking.goods.name"),
				ZH_WORDS_GETTER("procurement_tracking.node.attr"),
				ZH_WORDS_GETTER("procurement_tracking.warehouse.name"),
				ZH_WORDS_GETTER("procurement_tracking.node.unit"),
				ZH_WORDS_GETTER("procurement_tracking.node.price"),
				ZH_WORDS_GETTER("procurement_tracking.node.nums"),
				ZH_WORDS_GETTER("procurement_tracking.node.total"),
				ZH_WORDS_GETTER("procurement_tracking.field.state"),
				ZH_WORDS_GETTER("procurement_tracking.node.nns"),
				ZH_WORDS_GETTER("procurement_tracking.node.nmy"),
				ZH_WORDS_GETTER("procurement_tracking.node.nmy"),
				ZH_WORDS_GETTER("procurement_tracking.field.arrival"),
				ZH_WORDS_GETTER("procurement_tracking.field.data"),
			});

			// 写入数据
			int row = 2;
			int col = 1;
			for (auto item : *(result->rows.get())) {
				col = 1;
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, item->supplier);
				ex->setCellValue(row, col++, item->goodsName);
				ex->setCellValue(row, col++, item->attr);
				ex->setCellValue(row, col++, item->unit);
				ex->setCellValue(row, col++, item->warehouse);
				ex->setCellValue(row, col++, std::to_string(item->price));
				ex->setCellValue(row, col++, std::to_string(item->nums));
				ex->setCellValue(row, col++, std::to_string(item->nums - item->nns));
				ex->setCellValue(row, col++, std::to_string(item->nns));
				ex->setCellValue(row, col++, std::to_string(item->nmy));
				ex->setCellValue(row, col++, item->arrival);
				// 状态转换 - 英文转中文
				String displayState;
				if (item->state == "completed") {
					displayState = ZH_WORDS_GETTER("procurement_tracking.status.completed");
				} else if (item->state == "partial") {
					displayState = ZH_WORDS_GETTER("procurement_tracking.status.partial");
				} else if (item->state == "pending") {
					displayState = ZH_WORDS_GETTER("procurement_tracking.status.pending");
				} else {
					displayState = item->state;
				}
				ex->setCellValue(row, col, displayState);
				ex->setRowProperties(row++);
			}
		});

	// 封装文件内容
	const char* charData = reinterpret_cast<const char*>(buff.data());
	auto fstring = String(charData, buff.size());

	// 设置响应头
	auto response = createResponse(Status::CODE_200, fstring);
	std::string filename = "rp-procurement-tracking-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	return response;
}


