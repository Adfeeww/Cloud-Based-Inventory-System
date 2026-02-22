#pragma once
#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_SERVICE_H
#define _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_SERVICE_H

#include "domain/query/product_inventory_transactions_report/ProductInventoryTransactionsReportQuery.h"
#include "domain/dto/product_inventory_transactions_report/ProductInventoryTransactionsReportDTO.h"
#include "dao/product_inventory_transactions_report/ProductInventoryTransactionsReportDAO.h"
#include "dao/product_inventory_transactions_report/ProductInventoryTransactionsReportMapper.h"
#include "domain/do/product_inventory_transactions_report/ProductInventoryTransactionsReportDO.h"
#include "domain/vo/product_inventory_transactions_report/ProductInventoryTransactionsReportVO.h"

/**
 * 采购付款表查询服务实现
 */
class ProductInventoryTransactionsReportService
{
public:
	// 分页查询所有数据
	ProductInventoryTransactionsReportPageDTO::Wrapper listAll(const ProductInventoryTransactionsReportQuery::Wrapper& query);
};

#endif // !_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_SERVICE_H