#include "stdafx.h"
#include "ContactUnitArrearsReportService.h"
#include "../../dao/contact_unit_arrears_report/ContactUnitArrearsReportDAO.h"
#include "id/UuidFacade.h"
#include "SimpleDateTimeFormat.h"

ContactUnitArrearsReportPageDTO::Wrapper ContactUnitArrearsReportService::listAll(const ContactUnitArrearsReportQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = ContactUnitArrearsReportPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	ContactUnitArrearsReportDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)
	{
		return pages;
	}

	// 分页查询数据
	pages->total = count;
	pages->calcPages();
	list<ContactUnitArrearsReportViewDO> result = dao.selectWithPage(query);
	// 将DO转换成DTO
	for (ContactUnitArrearsReportViewDO& sub : result)
	{
		auto dto = ContactUnitArrearsReportDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, contactType, ContactType, name, Name, number, Number);
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, receivableBal, ReceivableBal, payableBal, PayableBal, data, Data);
		pages->addData(dto);
	}
	return pages;
}