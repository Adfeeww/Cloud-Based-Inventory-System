#include "stdafx.h"
#include "CashBankListController.h"
#include "ApiHelper.h"
#include "../../service/cash_bank_list/CashBankListService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
// FastDFS需要导入的头
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

CashBankListPageJsonVO::Wrapper CashBankListController::execQueryCashBankList(const CashBankListQuery::Wrapper& query)
{
    // 定义返回数据对象
    auto jvo = CashBankListPageJsonVO::createShared();

    // 参数校验
    // 非空校验
    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    CashBankListService service;
    auto result = service.listAll(query);

    jvo->success(result);

    //响应结果
    return jvo;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> CashBankListController::execExportCashBankList(const CashBankListQuery::Wrapper& query)
{
    // 参数非空校验
    if (!query)
    {
        return createResponse(Status::CODE_400, "参数无效：查询条件不能为空");
    }

    // 定义Service并查询数据
    CashBankListService service;
    auto result = service.listAll(query);

    // 将数据写入Excel
    auto buff = ExcelComponent().writeVectorToBuff("cash_bank_list",
        [result](ExcelComponent* ex)
        {
            // 写入表头
            std::vector<std::string> headers = {
                ZH_WORDS_GETTER("cashBank.field.accountName"),
                ZH_WORDS_GETTER("cashBank.field.type"),
                ZH_WORDS_GETTER("cashBank.field.frame"),
                ZH_WORDS_GETTER("cashBank.field.businessEntity"),
                ZH_WORDS_GETTER("cashBank.field.time"),
                ZH_WORDS_GETTER("cashBank.field.number"),
                ZH_WORDS_GETTER("cashBank.field.income"),
                ZH_WORDS_GETTER("cashBank.field.outcome"),
                ZH_WORDS_GETTER("cashBank.field.balance"),
                ZH_WORDS_GETTER("cashBank.field.user"),
                ZH_WORDS_GETTER("cashBank.field.data")
            };
            ex->addHeader(headers);

            int row = 2; // Excel行号从2开始（第1行是表头）
            std::string exName = "slakdjfk";
            for (auto item : *(result->rows.get()))
            {
                if (item->accountName != exName)
                {
                    ex->setCellValue(row, 1, item->accountName ? item->accountName : "");
                    ex->setCellValue(row, 7, item->accountTotalIncome ? to_string(*item->accountTotalIncome) : "0");
                    ex->setCellValue(row, 8, item->accountTotalOutcome ? to_string(*item->accountTotalOutcome) : "0");
                    ex->setCellValue(row, 9, item->balance ? to_string(*item->balance) : "0");
                    ex->setRowProperties(row++);
                    ex->setCellValue(row, 2, ZH_WORDS_GETTER("cashBank.field.initial"));
                    ex->setCellValue(row, 9, item->initial ? to_string(*item->initial) : "0");
                    ex->setRowProperties(row++);
                }
                int col = 1;
                ex->setCellValue(row, col++, item->accountName ? "" : "");
                ex->setCellValue(row, col++, item->type ? item->type : "");
                ex->setCellValue(row, col++, item->frame ? item->frame : "");
                ex->setCellValue(row, col++, item->businessEntity ? item->businessEntity : "");
                ex->setCellValue(row, col++, item->time ? item->time : "");
                ex->setCellValue(row, col++, item->number ? item->number : "");
                ex->setCellValue(row, col++, item->income ? to_string(*item->income) : "0");
                ex->setCellValue(row, col++, item->outcome ? to_string(*item->outcome) : "0");
                ex->setCellValue(row, col++, item->balance ? to_string(*item->balance) : "0");
                ex->setCellValue(row, col++, item->user ? item->user : "");
                ex->setCellValue(row, col++, item->data ? item->data : "");
                exName = item->accountName ? item->accountName : "";
                ex->setRowProperties(row++);
            }

        });

    // 组装下发数据与响应
    const char* charData = reinterpret_cast<const char*>(buff.data());
    auto fstring = String(charData, buff.size());

    ZO_CREATE_DFS_CLIENT_URL(dfs, urlPrefix);
    std::string filepath = dfs.uploadFile(charData, buff.size(), "xlsx");
    std::string downloadUrl = urlPrefix + filepath;
    OATPP_LOGD("Multipart", "download url='%s'", downloadUrl.c_str());

    auto response = createResponse(Status::CODE_200, fstring);
    std::string filename = "rp-cash-bank-" + SimpleDateTimeFormat::format() + ".xlsx";
    response->putHeader("Content-Disposition", "attachment; filename=" + filename);
    response->putHeader(Header::CONTENT_TYPE, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

    return response;
}