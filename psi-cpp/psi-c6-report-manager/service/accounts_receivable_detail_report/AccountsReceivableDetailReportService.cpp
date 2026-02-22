#include "stdafx.h"
#include "AccountsReceivableDetailReportService.h"
#include "../../dao/accounts_receivable_detail_report/AccountsReceivableDetailReportDAO.h"
#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"

AccountsReceivableDetailReportPageDTO::Wrapper AccountsReceivableDetailReportService::listAll(const AccountsReceivableDetailReportQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = AccountsReceivableDetailReportPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	AccountsReceivableDetailReportDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)
	{
		return pages;
	}

	// 分页查询数据
	pages->total = count;
	pages->calcPages();
	list<AccountsReceivableDetailReportViewDO> result = dao.selectWithPage(query);
	// 将DO转换成DTO
	for (AccountsReceivableDetailReportViewDO& sub : result)
	{
		auto dto = AccountsReceivableDetailReportDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, customer, Customer, type, Type, frame, Frame);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, time, Time, number, Number);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, addReceivable, AddReceivable, addAdvance, AddAdvance, arBalance, ArBalance);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, data, Data);
		pages->addData(dto);
	}
	return pages;
}