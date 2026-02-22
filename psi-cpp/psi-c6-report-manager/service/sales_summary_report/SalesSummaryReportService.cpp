#include "stdafx.h"
#include "SalesSummaryReportService.h"
#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"
#include "Macros.h"
//#define ZO_STAR_DOMAIN_DO_TO_DTO(target, src, ...) ZO_STAR_EXPAND(ZO_STAR_PASTE(target, src, ZO_STAR_DOMAIN_FILED_DO_TO_DTO, __VA_ARGS__))

SalesSummaryReportPageDTO::Wrapper SalesSummaryReportService::listAll(const SalesSummaryReportQuery::Wrapper& query){

	//std::cout << "调用Service函数" << std::endl;

	auto page = SalesSummaryReportPageDTO::createShared();
	page->pageIndex = query->pageIndex;
	page->pageSize = query->pageSize;

	SalesSummaryReportDAO dao;
	uint64_t count = dao.getCount(query);

	if (count <= 0)
	{
		//std::cout << "数据少于0" << std::endl;

		return page;
	}

	page->total = count;
	page->calcPages();

	list<SalesSummaryReportDO> result = dao.selectWithPage(query);
	for (SalesSummaryReportDO& sub : result)
	{
		auto dto = SalesSummaryReportDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(
			dto, sub,
			goods, Goods,
			attr,Attr,
			warehouse, Warehouse,
			unit,Unit,
			sale_price, SalePrice,
			sale_amount, SaleNums,
			sale_sum,  SaleTotal,
			return_price, SrePrice,
			return_amount, SreNums,
			return_sum, SreTotal,
			summary_amount, TotalNums,
			summary_sum, TotalAmount
		);
		page->addData(dto);

	}
	return page;
}

