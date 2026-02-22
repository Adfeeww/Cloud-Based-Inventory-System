#pragma once
#ifndef _PURCHASE_PAYMENTS_REPORT_SERVICE_H
#define _PURCHASE_PAYMENTS_REPORT_SERVICE_H

#include "domain/query/purchase_payments_report/PurchasePaymentsReportQuery.h"
#include "domain/dto/purchase_payments_report/PurchasePaymentsReportDTO.h"
#include "dao/purchase_payments_report/PurchasePaymentsReportDAO.h"
#include "dao/purchase_payments_report/PurchasePaymentsReportMapper.h"
#include "domain/do/purchase_payments_report/PurchasePaymentsReportDO.h"
#include "domain/vo/purchase_payments_report/PurchasePaymentsReportVO.h"

/**
 * 商品收发明细表查询服务实现
 */
class PurchasePaymentsReportService
{
public:
	// 分页查询所有数据
	PurchasePaymentsReportPageDTO::Wrapper listAll(const PurchasePaymentsReportQuery::Wrapper& query);
};

#endif // _PURCHASE_PAYMENTS_REPORT_SERVICE_H