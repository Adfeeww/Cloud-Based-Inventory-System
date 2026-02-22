#pragma once
#ifndef _PURCHASE_PAYMENTS_REPORT_DAO_H
#define _PURCHASE_PAYMENTS_REPORT_DAO_H
#include "BaseDAO.h"
#include <string>
#include <memory>
#include "../../domain/do/purchase_payments_report/PurchasePaymentsReportDO.h"
#include "../../domain/query/purchase_payments_report/PurchasePaymentsReportQuery.h"

/**
 * 采购付款表数据库操作实现
 */
class PurchasePaymentsReportDAO : public BaseDAO
{
public:
	// 分页查询数据
	std::list<PtrPprViewDO> selectWithPage(const PurchasePaymentsReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize);

	// 统计数据条数
	uint64_t count(const PurchasePaymentsReportQuery::Wrapper& query);
private:
	//inline std::string queryConditionBuilder(const PurchasePaymentsReportQuery::Wrapper& query, SqlParams& params);
};

#endif // !_PURCHASE_PAYMENTS_REPORT_DAO_H