#include "ProcurementRankingReportService.h"
#include "stdafx.h"

ProcurementRankingPageDTO::Wrapper ProcurementRankingService::listAll(const ProcurementRankingQuery::Wrapper& query)
{
	auto pages = ProcurementRankingPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	//查询数据总条数
	ProcurementRankingDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)	return pages;
	pages->total = count;
	pages->calcPages();
	list<PtrProcurementRankingViewDO> result = dao.selectWithPage(query);
	// 将DO转换成DTO
	for (PtrProcurementRankingViewDO& sub : result)
	{
		auto dto = ProcurementRankingDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, (*sub.get()), name, Name, number, Number, spec, Spec, \
			attr, Attr, unit, Unit, nums, Nums, dsc, Dsc, tat, Tat, tpt, Tpt, bct, Bct, uct, Uct);
		pages->addData(dto);
	}
	return pages;
}
