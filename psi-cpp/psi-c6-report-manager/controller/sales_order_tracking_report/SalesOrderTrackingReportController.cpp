#include "stdafx.h"
#include "SalesOrderTrackingReportController.h"
#include "../../service/sales_order_tracking_report/SalesOrderTrackingReportService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
// FastDFS需要导入的头
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

SalesOrderTrackingReportPageVO::Wrapper SalesOrderTrackingReportController::execQuerySOTR(const SalesOrderTrackingReportQuery::Wrapper& query)
{
	// 定义一个Service
	SalesOrderTrackingReportService service;
	// 查询数据
	auto result = service.listAll(query);
	// 定义返回数据对象，响应结果
	auto pageVO = SalesOrderTrackingReportPageVO::createShared();
	//// 参数校验,假设校验的是查询时排序方式不能为空
	//if (!query->sortType)
	//{
	//	pageVO->init(nullptr, RS_PARAMS_INVALID);
	//	return pageVO;
	//}
	pageVO->success(result);
	return pageVO;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> SalesOrderTrackingReportController::execQuerySOTRX(const SalesOrderTrackingReportQuery::Wrapper& query)
{
	// 定义一个Service
	SalesOrderTrackingReportService service;
	// 查询数据
	auto result = service.listAll(query);

	// 将数据写入到Excel中
	auto buff = ExcelComponent().writeVectorToBuff("sor",
		[result](ExcelComponent* ex) {
			// 写入表头
			ex->addHeader({
				ZH_WORDS_GETTER("sales_order_tracking_report.sor.frame"),//所属组织
				ZH_WORDS_GETTER("sales_order_tracking_report.sor.customer"),//客户
				ZH_WORDS_GETTER("sales_order_tracking_report.sor.time"),//单据时间
				ZH_WORDS_GETTER("sales_order_tracking_report.sor.number"),//单据编号

				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.goods"),//商品名称           有折叠选项
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.attr"),//辅助属性
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.warehouse"),//仓库信息 有所有仓库的名称供选择
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.unit"),//单位
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.price"),//单价
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.nums"),//数量
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.total"),//金额
				ZH_WORDS_GETTER("sales_order_tracking_report.sor.state"),//出库状态（0:未出库|1:部分出库|2:已出库|3:关闭）
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.unshippedQuantity"),//未出库数量
				ZH_WORDS_GETTER("sales_order_tracking_report.sorinfo.unshippedAmount"),//未出库金额
				ZH_WORDS_GETTER("sales_order_tracking_report.sor.arrival"),//到货日期
				ZH_WORDS_GETTER("sales_order_tracking_report.sor.data")//订单整体备注
				});
			// 写入数据
			int row = 2;
			int col = 1;
			string state0 = ZH_WORDS_GETTER("sales_order_tracking_report.sor.state0");
			string state1 = ZH_WORDS_GETTER("sales_order_tracking_report.sor.state1");
			string state2 = ZH_WORDS_GETTER("sales_order_tracking_report.sor.state2");
			string state3 = ZH_WORDS_GETTER("sales_order_tracking_report.sor.state3");
			for (auto item : *(result->rows.get())) {
				col = 1;
				ex->setCellValue(row, col++, item->frame);
				ex->setCellValue(row, col++, item->customer);
				ex->setCellValue(row, col++, item->time);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, item->goods);
				ex->setCellValue(row, col++, item->attr);
				ex->setCellValue(row, col++, item->warehouse);
				ex->setCellValue(row, col++, item->unit);
				ex->setCellValue(row, col++, std::to_string(item->price));
				ex->setCellValue(row, col++, std::to_string(item->nums));
				ex->setCellValue(row, col++, std::to_string(item->total));
				if (item->state == "Unshipped") ex->setCellValue(row, col++, state0);  //使用中文词典获取 未出库
				else if(item->state == "Partially Shipped") ex->setCellValue(row, col++, state1);  //使用中文词典获取 部分出库
				else if (item->state == "Shipped") ex->setCellValue(row, col++, state2);  //使用中文词典获取 已出库
				else ex->setCellValue(row, col++, state3);  //使用中文词典获取 关闭
				ex->setCellValue(row, col++, std::to_string(item->unshippedQuantity));
				ex->setCellValue(row, col++, std::to_string(item->unshippedAmount));
				ex->setCellValue(row, col++, item->arrival);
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
	std::string filename = "rp-sor-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	// 响应成功结果
	return response;

	/*auto body = oatpp::String("");

	auto resp = createResponse(oatpp::web::protocol::http::Status::CODE_200, body);

	resp->putHeader("Content-Type", "application/octet-stream");
	resp->putHeader("Content-Disposition", "attachment; filename=\"sales_order_tracking_report.xlsx\"");

	return resp;*/
}
