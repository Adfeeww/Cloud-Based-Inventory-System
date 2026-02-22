#include "stdafx.h"
#include "SalesOrderTrackingReportService.h"
#include "../../dao/sales_order_tracking_report/SalesOrderTrackingReportDAO.h"
#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"

SalesOrderTrackingReportPageDTO::Wrapper SalesOrderTrackingReportService::listAll(const SalesOrderTrackingReportQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = SalesOrderTrackingReportPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	SalesOrderTrackingReportDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)
	{
		return pages;
	}

	// 分页查询数据
	pages->total = count;
	pages->calcPages();
	list<SalesOrderTrackingReportViewDO> result = dao.selectWithPage(query);
	// 将DO转换成DTO
	for (SalesOrderTrackingReportViewDO& sub : result)
	{
		auto dto = SalesOrderTrackingReportDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, frame, Frame, customer, Customer, time, Time, number, Number);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, goods, Goods, attr, Attr, warehouse, Warehouse);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, unit, Unit, price, Price, nums, Nums, total, Total);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, state, State, unshippedQuantity, UnshippedQuantity, unshippedAmount, UnshippedAmount);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, arrival, Arrival, data, Data);
		pages->addData(dto);
	}
	return pages;
}