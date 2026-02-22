#include "stdafx.h"
#include "AccountPayableAgingReportController.h"
#include "service/account_payable_aging_report/AccountPayableAgingReportService.h"
#include "ExcelComponent.h"
#include <sstream>
#include <iomanip>

//查询接口
AccountPayableAgingReportPageVO::Wrapper AccountPayableAgingReportController::execQueryAPAR(const AccountPayableAgingReportQuery::Wrapper& query)
{
    // 定义返回对象
    auto pageVo = AccountPayableAgingReportPageVO::createShared();
    
    
    // 必选字段非空校验：类型不能为空
    if (!query->type) {
        pageVo->init(nullptr, RS_PARAMS_INVALID);
        return pageVo;
    }
    
    

    try {
        // 调用 Service 层查询数据
        AccountPayableAgingReportService service;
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

//导出接口
std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> AccountPayableAgingReportController::execQueryAPARX(const AccountPayableAgingReportQuery::Wrapper& query)
{
	AccountPayableAgingReportService service;
	auto result = service.listAll(query);
	auto buff = ExcelComponent().writeVectorToBuff("account_payable_aging_report",
		[result](ExcelComponent* ex) {
			// 添加表头
			ex->addHeader({
				ZH_WORDS_GETTER("account_payable_aging_report.field.customer_name"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.category"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.frame"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.time"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.number"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.cw"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.pia"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.balance"),
				ZH_WORDS_GETTER("account_payable_aging_report.field.data")
			});

			int row = 2;
			int col = 1;
			// 填充表数据
			for (const auto& item : *(result->rows.get())) {
				col = 1;
				// 基本信息
				ex->setCellValue(row, col++, item->customer_name ? item->customer_name->c_str() : "");
				ex->setCellValue(row, col++, item->category ? item->category->c_str() : "");
				ex->setCellValue(row, col++, item->frame ? item->frame->c_str() : "");
				ex->setCellValue(row, col++, item->time ? item->time->c_str() : "");
				ex->setCellValue(row, col++, item->number ? item->number->c_str() : "");

				// 增加应付款（数值，保留2位小数）
				std::ostringstream cwStream;
				cwStream << std::fixed << std::setprecision(2) << (item->cw ? *item->cw : 0.0);
				ex->setCellValue(row, col++, cwStream.str());

				// 增加预付款（数值，保留2位小数）
				std::ostringstream piaStream;
				piaStream << std::fixed << std::setprecision(2) << (item->pia ? *item->pia : 0.0);
				ex->setCellValue(row, col++, piaStream.str());

				// 应付款余额（数值，保留2位小数）
				std::ostringstream balanceStream;
				balanceStream << std::fixed << std::setprecision(2) << (item->balance ? *item->balance : 0.0);
				ex->setCellValue(row, col++, balanceStream.str());

				// 备注
				ex->setCellValue(row, col++, item->data ? item->data->c_str() : "");

				row++;
			}
		}
	);
	const char* charData = reinterpret_cast<const char*>(buff.data());
	auto fstring = String(charData, buff.size());

	// 构建响应头
	auto response = createResponse(Status::CODE_200, fstring);

	// 设置响应头信息
	std::string filename = "account_payable_aging_report.xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	return response;
}
#define _CRT_SECURE_NO_WARNINGS