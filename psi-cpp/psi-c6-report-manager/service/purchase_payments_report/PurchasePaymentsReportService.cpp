#include "stdafx.h"
#include "PurchasePaymentsReportService.h"
#include "id/UuidFacade.h"
#include "../../dao/purchase_payments_report/PurchasePaymentsReportDAO.h"
// 放到最后导入防止编译冲突
#include "SimpleDateTimeFormat.h"
#include "Macros.h"


inline Receipt_Dispatch::Wrapper createReceipt_Dispatch(double cost, int64_t quantity, double tatal_cost) {
	auto receipt_dispatch = Receipt_Dispatch::createShared();
	receipt_dispatch->cost = cost;
	receipt_dispatch->quantity = quantity;
	receipt_dispatch->tatal_cost = tatal_cost;
	return receipt_dispatch;
}

// 内联函数：将DO对象映射为DTO对象
inline void mapPurchasePaymentsReport(const PtrPprViewDO& source, PurchasePaymentsReportDTO::Wrapper& target) {
	// 基本商品信息
	target->bill_type = source->getBillType();
	target->frame = source->getFrame();
	target->associated_companies = source->getAssociatedCompanies();
	target->time = source->getTime();
	target->number = source->getNumber();
	target->goods = source->getGoods();
	target->attr = source->getAttr();
	target->warehouse = source->getWarehouse();
	target->unit = source->getUnit();

	// 入库数据
	target->stock_receipt = createReceipt_Dispatch(source->getStockReceiptUct(), source->getStockReceiptUns(), source->getStockReceiptBct());
	// 出库数据
	target->stock_issue = createReceipt_Dispatch(source->getStockIssueUct(), source->getStockIssueUns(), source->getStockIssueBct());
	// 汇总数据
	target->summary = createReceipt_Dispatch(source->getSummaryUct(), source->getSummaryUns(), source->getSummaryBct());
}


PurchasePaymentsReportPageDTO::Wrapper PurchasePaymentsReportService::listAll(const PurchasePaymentsReportQuery::Wrapper& query) {

	// 构建返回对象
	auto page = PurchasePaymentsReportPageDTO::createShared();
	page->pageIndex = query->pageIndex;
	page->pageSize = query->pageSize;

	// 查询数据总条数
	PurchasePaymentsReportDAO dao;

	// 分页查询数据
	list<PtrPprViewDO> result = dao.selectWithPage(query, page->pageIndex, page->pageSize);

	// 如果没有数据，直接返回
	if (result.empty()) {
		//cout << "no data";
		page->total = v_int64(0);
		page->pages = v_int64(0);
		return page;
	}

	// 将DO转换成DTO
	for (PtrPprViewDO& sub : result)
	{
		auto dto = PurchasePaymentsReportDTO::createShared();
		mapPurchasePaymentsReport(sub, dto);

		page->addData(dto);
	}

	// 计算总数和总页数
	// 注意：由于当前 SQL 使用 CTE 和窗口函数，统计总数需要单独查询
	// 这里先使用当前页数据量作为总数（实际项目中应实现 getCount 方法）
	page->total = v_int64(result.size());
	page->calcPages();

	return page;
}