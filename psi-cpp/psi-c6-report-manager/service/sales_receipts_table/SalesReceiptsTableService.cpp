#include "stdafx.h"
#include "SalesReceiptsTableService.h"
#include "dao/sales_receipts_table/SalesReceiptsTableDAO.h"
#include "domain/do/sales_receipts_table/SalesReceiptsTableDO.h"

// 分页查询
SalesReceiptsTablePageDTO::Wrapper SalesReceiptsTableService::listWithPage(const SalesReceiptsTableQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = SalesReceiptsTablePageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	SalesReceiptsTableDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)
	{
		return pages;
	}

	// 分页查询数据
	pages->total = count;
	pages->calcPages();
	list<SalesReceiptsTableDO> result = dao.selectWithPage(query);
	// 将DO转换成DTO
	for (SalesReceiptsTableDO& sub : result)
	{
		auto dto = SalesReceiptsTableDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, type, Type, frame, Frame, customer, Customer, time, Time, number, Number, total, Total, actual, Actual, money, Money, balance, Balance, rate, Rate, nucleus, Nucleus, data, Data);
		pages->addData(dto);
	}
	return pages;
}

// 全部查询（下载）
//SalesReceiptsTablePageDTO::Wrapper SalesReceiptsTableService::listAll(const SalesReceiptsTableQuery::Wrapper& query)
//{
//
//}

