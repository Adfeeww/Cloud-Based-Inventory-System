#pragma once
#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_SERVICE_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_SERVICE_
#include "domain/vo/accounts_receivable_detail_report/AccountsReceivableDetailReportVO.h"
#include "domain/query/accounts_receivable_detail_report/AccountsReceivableDetailReportQuery.h"
#include "domain/dto/accounts_receivable_detail_report/AccountsReceivableDetailReportDTO.h"

/**
 * 应收账款明细表查询服务实现
 */
class AccountsReceivableDetailReportService
{
public:
	// 分页查询所有数据
	AccountsReceivableDetailReportPageDTO::Wrapper listAll(const AccountsReceivableDetailReportQuery::Wrapper& query);

};

#endif // _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_SERVICE_