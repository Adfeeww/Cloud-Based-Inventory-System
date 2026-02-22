#include "stdafx.h"
#include "ProductInventoryTransactionsReportService.h"
#include "id/UuidFacade.h"
#include "../../dao/product_inventory_transactions_report/ProductInventoryTransactionsReportDAO.h"
// 放到最后导入防止编译冲突
#include "SimpleDateTimeFormat.h"
#include "Macros.h"

// 内联函数：将DO对象映射为DTO对象
inline void mapProductInventoryTransactionsReport(const PtrPitrViewDO& source, ProductInventoryTransactionsReportDTO::Wrapper& target) {
	// 基本商品信息
	target->bill_type = source->getBillType();
	target->frame = source->getFrame();
	target->seller = source->getSeller();
	target->time = source->getTime();
	target->number = source->getNumber();
	target->amount_documents = source->getAmount_documents();
	target->actual_amount = source->getActual_amount();
	target->bill_document = source->getBill_document();
	target->amount_payable = source->getAmount_payable();
	target->rate_payment = source->getRate_payment();
	target->verification_status = source->getVerification_status();
	target->data = source->getData();
}


ProductInventoryTransactionsReportPageDTO::Wrapper ProductInventoryTransactionsReportService::listAll(const ProductInventoryTransactionsReportQuery::Wrapper& query) {

	// 构建返回对象
	auto page = ProductInventoryTransactionsReportPageDTO::createShared();
	page->pageIndex = query->pageIndex;
	page->pageSize = query->pageSize;

	//Log
	cout << "query->pageIndex:" << query->pageIndex << endl;
	cout << "query->pageSize:" << query->pageSize << endl;

	// 查询数据总条数
	ProductInventoryTransactionsReportDAO dao;
	//uint64_t count = dao.count(query);
	////Log
	//cout << "count:" << count << endl;
	//cout << "-----------------------------------------------------" << endl;
	//if (count <= 0)
	//{
	//	return page;
	//}


	// 分页查询数据
	/*page->total = count;
	page->calcPages();*/
	list<PtrPitrViewDO> result = dao.selectWithPage(query, page->pageIndex, page->pageSize);

	// 如果没有数据，直接返回
	if (result.empty()) {
		//cout << "no data";
		page->total = v_int64(0);
		page->pages = v_int64(0);
		return page;
	}

	// 将DO转换成DTO
	for (PtrPitrViewDO& sub : result)
	{
		auto dto = ProductInventoryTransactionsReportDTO::createShared();

		mapProductInventoryTransactionsReport(sub, dto);

		/*ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, sub,
			id, Id,
			bill_type, BillType,
			frame, Frame,
			seller, Seller,
			time, Time,
			number, Number,
			amount_documents, Amount_documents,
			actual_amount, Actual_amount,
			bill_document, Bill_document,
			amount_payable, Amount_payable,
			rate_payment, Rate_payment,
			verification_status, Verification_status,
			data, Data
		);*/

		page->addData(dto);
	}

	// 计算总数和总页数
	// 注意：由于当前 SQL 使用 CTE 和窗口函数，统计总数需要单独查询
	// 这里先使用当前页数据量作为总数（实际项目中应实现 getCount 方法）
	page->total = v_int64(result.size());
	page->calcPages();

	return page;
}