#include "stdafx.h"
#include "AccountsReceivableDetailReportController.h"
#include "../../service/accounts_receivable_detail_report/AccountsReceivableDetailReportService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
// FastDFS需要导入的头
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

AccountsReceivableDetailReportPageVO::Wrapper AccountsReceivableDetailReportController::execQueryARDR(const AccountsReceivableDetailReportQuery::Wrapper& query)
{
	// 定义一个Service
	AccountsReceivableDetailReportService service;
	// 查询数据
	auto result = service.listAll(query);
	// 定义返回数据对象，响应结果
	auto pageVO = AccountsReceivableDetailReportPageVO::createShared();
	//// 参数校验,假设校验的是查询时排序方式不能为空
	//if (!query->imytType)
	//{
	//	pageVO->init(nullptr, RS_PARAMS_INVALID);
	//	return pageVO;
	//}
	pageVO->success(result);
	return pageVO;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> AccountsReceivableDetailReportController::execQueryARDRX(const AccountsReceivableDetailReportQuery::Wrapper& query)
{
	// 定义一个Service
	AccountsReceivableDetailReportService service;
	// 查询数据
	auto result = service.listAll(query);

	// 将数据写入到Excel中
	auto buff = ExcelComponent().writeVectorToBuff("AccountsReceivableDetailReport",
		[result](ExcelComponent* ex) {
			// 写入表头
			ex->addHeader({
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.customer"),//客户           有折叠选项

				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type"),//单据类型
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.frame"),//所属组织
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.time"),//单据时间
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.number"),//单据编号
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.addReceivable"),//增加应收款
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.addAdvance"),//增加预收款
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.arBalance"),//应收款余额
				ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.data")//备注
				});
			// 写入数据
			int row = 2;
			int col = 1;
			string type0 = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type0");
			string type1 = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type1");
			string type2 = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type2");
			string type3 = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.type3");
			for (auto item : *(result->rows.get())) {
				col = 1;
				ex->setCellValue(row, col++, item->customer);
				if (item->type == "SalesOrder") ex->setCellValue(row, col++, type0);  //使用中文词典获取 销售单
				else if (item->type == "SalesReturnOrder") ex->setCellValue(row, col++, type1);  //使用中文词典获取 销售退货单
				else if (item->type == "PaymentReceipt") ex->setCellValue(row, col++, type2);  //使用中文词典获取 收款单
				else ex->setCellValue(row, col++, type3);  //使用中文词典获取 其它收入单
				ex->setCellValue(row, col++, item->frame);
				ex->setCellValue(row, col++, item->time);
				ex->setCellValue(row, col++, item->number);
				ex->setCellValue(row, col++, std::to_string(item->addReceivable));
				ex->setCellValue(row, col++, std::to_string(item->addAdvance));
				ex->setCellValue(row, col++, std::to_string(item->arBalance));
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
	std::string filename = "rp-AccountsReceivableDetailReport-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	// 响应成功结果
	return response;

	/*auto body = oatpp::String("");

	auto resp = createResponse(oatpp::web::protocol::http::Status::CODE_200, body);

	resp->putHeader("Content-Type", "application/octet-stream");
	resp->putHeader("Content-Disposition", "attachment; filename=\"accounts_receivable_detail_report.xlsx\"");

	return resp;*/
}
