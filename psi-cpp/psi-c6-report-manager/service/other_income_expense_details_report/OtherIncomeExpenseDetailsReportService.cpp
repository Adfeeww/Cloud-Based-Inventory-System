#include "stdafx.h"
#include "OtherIncomeExpenseDetailsReportService.h"
#include "../../dao/other_income_expense_details_report/OtherIncomeExpenseDetailsReportDAO.h"
#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"

OtherIncomeExpenseDetailsReportPageDTO::Wrapper OtherIncomeExpenseDetailsReportService::listAll(const OtherIncomeExpenseDetailsReportQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = OtherIncomeExpenseDetailsReportPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	OtherIncomeExpenseDetailsReportDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)
	{
		return pages;
	}

	// 分页查询数据
	pages->total = count;
	pages->calcPages();
	list<OtherIncomeExpenseDetailsReportViewDO> result = dao.selectWithPage(query);
	// 将DO转换成DTO
	for (OtherIncomeExpenseDetailsReportViewDO& sub : result)
	{
		auto dto = OtherIncomeExpenseDetailsReportDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, type, Type, frame, Frame, contactUnit, ContactUnit, time, Time);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, number, Number, iet, Iet, iceTotal, IceTotal, oceTotal, OceTotal);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, account, Account, data, Data);
		pages->addData(dto);
	}
	return pages;
}