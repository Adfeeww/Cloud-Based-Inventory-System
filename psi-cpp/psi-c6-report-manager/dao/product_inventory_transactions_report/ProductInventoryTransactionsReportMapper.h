#pragma once

#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_WRAPPER_H_
#define _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_WRAPPER_H_
#include "Mapper.h"
#include "../../domain/do/product_inventory_transactions_report/ProductInventoryTransactionsReportDO.h"


/**
 * 采购付款表表字段匹配映射-创建智能指针对象
 */
class PtrProductInventoryTransactionsReportWrapper : public Mapper<PtrPitrViewDO>
{
public:
	PtrPitrViewDO mapper(ResultSet* resultSet) const override
	{
		PtrPitrViewDO data = std::make_shared<ProductInventoryTransactionsReportViewDO>();

		// 基本商品信息字段
		data->setBillType(resultSet->getString("bill_type"));
		data->setFrame(resultSet->getString("frame"));
		data->setSeller(resultSet->getString("seller"));
		data->setTime(resultSet->getString("time"));
		data->setNumber(resultSet->getString("number"));
		data->setAmount_documents(resultSet->getDouble("amount_documents"));
		data->setActual_amount(resultSet->getDouble("actual_amount"));
		data->setBill_document(resultSet->getDouble("bill_document"));
		data->setAmount_payable(resultSet->getDouble("amount_payable"));
		data->setRate_payment(resultSet->getDouble("rate_payment"));
		data->setVerification_status(resultSet->getString("verification_status"));
		data->setData(resultSet->getString("data"));

		return data;
	}
};

#endif //_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_WRAPPER_H_