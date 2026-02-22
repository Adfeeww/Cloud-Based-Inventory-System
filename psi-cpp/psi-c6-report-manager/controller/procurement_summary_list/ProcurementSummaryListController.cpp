#include <iomanip>
#include <sstream>
#include<cstdint>
#include "stdafx.h"
#include "ProcurementSummaryListController.h"
#include "../../service/procurement_summary_list/ProcurementSummaryListService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"
// FastDFS需要导入的头
#include "ServerInfo.h"
#include "NacosClient.h"
#include "FastDfsClient.h"

ProcurementSummaryListPageJsonVO::Wrapper ProcurementSummaryListController::execQueryProcurementSummaryList(const ProcurementSummaryListQuery::Wrapper& query)
{
    auto jvo = ProcurementSummaryListPageJsonVO::createShared();

    // 参数校验
    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    ProcurementSummaryListService service;
    auto result = service.listAll(query);

    jvo->success(result);
    return jvo;
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> ProcurementSummaryListController::execExportProcurementSummaryList(const ProcurementSummaryListQuery::Wrapper& query)
{
    if (!query)
    {
        return createResponse(Status::CODE_400, "参数无效：查询条件不能为空");
    }
    ProcurementSummaryListService service;
    auto result = service.listAll(query);

    // 确定是否需要新增第一列
    string firstColHeader = ""; 
    bool needFirstCol = false;

    // 处理查询条件（supplier/user/people有值时）
    if (query->supplier && !query->supplier.getValue("").empty()) {
        firstColHeader = ZH_WORDS_GETTER("procurementSummary.field.supplier");  // 表头：供应商
        needFirstCol = true;
    }
    else if (query->user && !query->user.getValue("").empty()) {
        firstColHeader = ZH_WORDS_GETTER("procurementSummary.field.user");      // 表头：用户
        needFirstCol = true;
    }
    else if (query->people && !query->people.getValue("").empty()) {
        firstColHeader = ZH_WORDS_GETTER("procurementSummary.field.people");    // 表头：关联人员
        needFirstCol = true;
    }
    
    // 处理排序方式（无查询条件时）
    else {
        string orderMethod = query->orderMethod ? query->orderMethod.getValue("") : "";
        if (orderMethod == ZH_WORDS_GETTER("procurementSummary.query.orderMS")) {
            firstColHeader = ZH_WORDS_GETTER("procurementSummary.field.supplier");
            needFirstCol = true;
        }
        else if (orderMethod == ZH_WORDS_GETTER("procurementSummary.query.orderMU")) {
            firstColHeader = ZH_WORDS_GETTER("procurementSummary.field.user");
            needFirstCol = true;
        }
        else if (orderMethod == ZH_WORDS_GETTER("procurementSummary.query.orderMP")) {
            firstColHeader = ZH_WORDS_GETTER("procurementSummary.field.people");
            needFirstCol = true;
        }
    }

    // 构建Excel表头（新增列+原有12个基础表头）
    auto buff = ExcelComponent().writeVectorToBuff("procurement_summary_list",
        [&query, result, needFirstCol, firstColHeader](ExcelComponent* ex)
        {
            std::vector<std::string> headers =
            {
                ZH_WORDS_GETTER("procurementSummary.field.goods"),
                ZH_WORDS_GETTER("procurementSummary.field.attr"),
                ZH_WORDS_GETTER("procurementSummary.field.warehouse"),
                ZH_WORDS_GETTER("procurementSummary.field.unit"),
                ZH_WORDS_GETTER("procurementSummary.field.buyPrice"),
                ZH_WORDS_GETTER("procurementSummary.field.buyNums"),
                ZH_WORDS_GETTER("procurementSummary.field.buyAmount"),
                ZH_WORDS_GETTER("procurementSummary.field.brePrice"),
                ZH_WORDS_GETTER("procurementSummary.field.breNums"),
                ZH_WORDS_GETTER("procurementSummary.field.breAmount"),
                ZH_WORDS_GETTER("procurementSummary.field.totalNums"),
                ZH_WORDS_GETTER("procurementSummary.field.totalAmount")
            };

            // 新增第一列表头（插入到最前面）
            if (needFirstCol)
            {
                headers.insert(headers.begin(), firstColHeader);
            }

            ex->addHeader(headers);

            int row = 2;
            for (auto item : *(result->rows.get()))
            {
                int col = 1;
                if (needFirstCol)
                {
                    if (query->supplier && !query->supplier.getValue("").empty()) {
                        ex->setCellValue(row, col++, item->supplier ? item->supplier : "");
                    }
                    else if (query->user && !query->user.getValue("").empty()) {
                        ex->setCellValue(row, col++, item->user ? item->user : "");
                    }
                    else if (query->people && !query->people.getValue("").empty()) {
                        ex->setCellValue(row, col++, item->people ? item->people : "");
                    }
                    else if (query->orderMethod == "按供应商") {
                        ex->setCellValue(row, col++, item->supplier ? item->supplier : "");
                    }
                    else if (query->orderMethod == "按用户") {
                        ex->setCellValue(row, col++, item->user ? item->user : "");
                    }
                    else if (query->orderMethod == "按人员") {
                        ex->setCellValue(row, col++, item->people ? item->people : "");
                    }
                }
                ex->setCellValue(row, col++, item->goods ? item->goods : "");
                ex->setCellValue(row, col++, item->attr ? item->attr : "");
                ex->setCellValue(row, col++, item->warehouse ? item->warehouse : "");
                ex->setCellValue(row, col++, item->unit ? item->unit : "");
                ex->setCellValue(row, col++, item->buyPrice ? to_string(*item->buyPrice) : "0");
                ex->setCellValue(row, col++, item->buyNums ? to_string(*item->buyNums) : "0");
                ex->setCellValue(row, col++, item->buyAmount ? to_string(*item->buyAmount) : "0");
                ex->setCellValue(row, col++, item->brePrice ? to_string(*item->brePrice) : "0");
                ex->setCellValue(row, col++, item->breNums ? to_string(*item->breNums) : "0");
                ex->setCellValue(row, col++, item->breAmount ? to_string(*item->breAmount) : "0");
                ex->setCellValue(row, col++, item->totalNums ? to_string(*item->totalNums) : "0");
                ex->setCellValue(row, col++, item->totalAmount ? to_string(*item->totalAmount) : "0");

                ex->setRowProperties(row++);
            }
        });

    const char* charData = reinterpret_cast<const char*>(buff.data());
    auto fstring = String(charData, buff.size());

    ZO_CREATE_DFS_CLIENT_URL(dfs, urlPrefix);
    string filepath = dfs.uploadFile(charData, buff.size(), "xlsx");
    string downloadUrl = urlPrefix + filepath;
    OATPP_LOGD("Multipart", "download url='%s'", downloadUrl.c_str());

    auto response = createResponse(Status::CODE_200, fstring);
    std::string filename = "rp-procurement-summary-list-" + SimpleDateTimeFormat::format() + ".xlsx";
    response->putHeader("Content-Disposition", "attachment; filename=" + filename);
    response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

    return response;
}