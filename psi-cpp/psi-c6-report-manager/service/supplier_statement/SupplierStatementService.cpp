#include "stdafx.h"
#include "SupplierStatementService.h"
#include "dao/supplier_statement/SupplierStatementDAO.h"
#include "domain/do/supplier_statement/SupplierStatementDO.h"

SupplierStatementPageDTO::Wrapper SupplierStatementService::listWithPage(const SupplierStatementQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = SupplierStatementPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	SupplierStatementDAO dao;
	uint64_t count = dao.count(query);
	/*if (count <= 0) //必有一行期初余额
	{
		return pages;
	}*/

	// 分页查询数据
	pages->total = count+1;
	pages->calcPages();
	
	// 期初余额
	auto balanceRes = dao.balanceCalc(query);
	auto balanceDto = SupplierStatementItemDTO::createShared();
	ZO_STAR_DOMAIN_DO_TO_DTO(balanceDto, balanceRes, bill, BillName, balance, Balance);
	pages->addData(balanceDto); 

	double currentBalance = balanceRes.getBalance();

	// 单据
	list<SupplierStatementItemDO> itemRes = dao.selectItems(query);
	if (query->type.getValue(0))//显示明细
	{
		for (SupplierStatementItemDO& sub : itemRes)
		{
			auto itemDto = SupplierStatementItemDTO::createShared();
			ZO_STAR_DOMAIN_DO_TO_DTO(itemDto, sub, bill, BillName, frame, Frame, time, Time, number, Number, total, Total, discount, Discount, actual, Actual, money, Money, data, Data);
			// 计算应付款余额
			currentBalance = currentBalance + sub.getActual() - sub.getMoney();
			itemDto->balance = currentBalance;
			// 明细
			list<SupplierStatementDetailDO> detailRes = dao.selectDetails(sub.getBill(), sub.getId());
			for (SupplierStatementDetailDO& sub : detailRes)
			{
				auto detailDto = SupplierStatementDetailDTO::createShared();
				ZO_STAR_DOMAIN_DO_TO_DTO(detailDto, sub, name, Name, attr, Attr, unit, Unit, price, Price, nums, Nums, dsc, Dsc, total, Total, tat, Tat, tpt, Tpt);
				itemDto->details->push_back(detailDto);
			}

			pages->addData(itemDto);
		}
	}
	else //隐藏明细
	{
		for (SupplierStatementItemDO& sub : itemRes)
		{
			auto itemDto = SupplierStatementItemDTO::createShared();
			ZO_STAR_DOMAIN_DO_TO_DTO(itemDto, sub, bill, BillName, frame, Frame, time, Time, number, Number, total, Total, discount, Discount, actual, Actual, money, Money, data, Data);
			// 计算应付款余额
			currentBalance = currentBalance + sub.getActual() - sub.getMoney();
			itemDto->balance = currentBalance;
			
			pages->addData(itemDto);
		}
	}
	return pages;
}
