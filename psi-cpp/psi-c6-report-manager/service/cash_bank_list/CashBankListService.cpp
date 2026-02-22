#include "stdafx.h"
#include "CashBankListService.h"
#include "../../dao/cash_bank_list/CashBankListDAO.h"
#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"

CashBankListPageDTO::Wrapper CashBankListService::listAll(const CashBankListQuery::Wrapper& query)
{
    auto pages = CashBankListPageDTO::createShared();
    pages->pageIndex = query->pageIndex;
    pages->pageSize = query->pageSize;

    CashBankListDAO dao;
    uint64_t totalCount = dao.count(query);
    std::cout << "------------" << totalCount << "----------" << std::endl;
    if (totalCount <= 0) {
        return pages;
    }

    pages->total = totalCount;
    pages->calcPages();

    // 查询包含direction的视图数据
    std::list<CashBankListViewDO> resultList = dao.selectWithPage(query);

    for (const auto& viewDO : resultList)
    {
        auto dto = CashBankListDTO::createShared();
        // 基础字段映射
        ZO_STAR_DOMAIN_DO_TO_DTO(dto, viewDO,
            accountName, AccountName,
            type, Type,
            frame, Frame,
            businessEntity, BusinessEntity,
            time, Time,
            number, Number,
            income, Income,
            outcome, Outcome,
            balance, Balance,
            user, User,
            data, Data,
            accountTotalIncome, AccountTotalIncome,
            accountTotalOutcome, AccountTotalOutcome,
            initial, Initial
        );

        pages->addData(dto);
    }

    return pages;
}