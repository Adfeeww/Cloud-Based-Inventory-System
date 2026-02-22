#pragma once

#ifndef _PURCHASE_PAYMENTS_REPORT_WRAPPER_H_
#define _PURCHASE_PAYMENTS_REPORT_WRAPPER_H_
#include "Mapper.h"
#include "../../domain/do/purchase_payments_report/PurchasePaymentsReportDO.h"


/**
 * 商品收发明细表字段匹配映射-创建智能指针对象
 */
class PtrPurchasePaymentsReportWrapper : public Mapper<PtrPprViewDO>
{
public:
	PtrPprViewDO mapper(ResultSet* resultSet) const override
	{
		PtrPprViewDO data = std::make_shared<PurchasePaymentsReportViewDO>();

		// 基本商品信息字段
		data->setId(resultSet->getString("id"));
		data->setBillType(resultSet->getString("bill_type"));
		data->setFrame(resultSet->getString("frame"));
		data->setAssociatedCompanies(resultSet->getString("associated_companies"));
		data->setTime(resultSet->getString("time"));
		data->setNumber(resultSet->getString("number"));
		data->setGoods(resultSet->getString("goods"));
		data->setAttr(resultSet->getString("attr"));
		data->setWarehouse(resultSet->getString("warehouse"));
		data->setUnit(resultSet->getString("unit"));

		// 入库数据字段
		data->setStockReceiptUct(resultSet->getDouble("stock_receiptUct"));
		data->setStockReceiptUns(resultSet->getInt64("stock_receiptUns"));
		data->setStockReceiptBct(resultSet->getDouble("stock_receiptBct"));

		// 出库数据字段
		data->setStockIssueUct(resultSet->getDouble("stock_issueUct"));
		data->setStockIssueUns(resultSet->getInt64("stock_issueUns"));
		data->setStockIssueBct(resultSet->getDouble("stock_issueBct"));


		// 汇总数据字段
		data->setSummaryUct(resultSet->getDouble("summaryUct"));
		data->setSummaryUns(resultSet->getInt64("summaryUns"));
		data->setSummaryBct(resultSet->getDouble("summaryBct"));

		return data;
	}
};

#endif //_PURCHASE_PAYMENTS_REPORT_WRAPPER_H_