#include "stdafx.h"
#include "ProcurementSummaryListService.h"
#include "../../dao/procurement_summary_list/ProcurementSummaryListDAO.h"
#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"

ProcurementSummaryListPageDTO::Wrapper ProcurementSummaryListService::listAll(const ProcurementSummaryListQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = ProcurementSummaryListPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	ProcurementSummaryListDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)
	{
		return pages;
	}

	// 分页查询数据
	pages->total = count;
	pages->calcPages();
	list<ProcurementSummaryListViewDO> result = dao.selectWithPage(query);
	// 将DO转换成DTO
	for (ProcurementSummaryListViewDO& sub : result)
	{
		auto dto = ProcurementSummaryListDTO::createShared();
		// 修复1：补充 attr 字段的转换（之前遗漏，导致attr始终为null）
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, goods, Goods, attr, Attr, warehouse, Warehouse,
			                     unit, Unit,buyPrice, BuyPrice, buyNums, BuyNums,
			                     buyAmount, BuyAmount, brePrice, BrePrice, breNums, BreNums,
			                     breAmount, BreAmount, totalNums, TotalNums, totalAmount, TotalAmount,
			                     supplier, Supplier, user, User, people, People,
			                     buyTotalAmount, BuyTotalAmount, breTotalAmount, BreTotalAmount, 
			                     summaryAmount, SummaryAmount);

		pages->addData(dto);
	}
	return pages;
}