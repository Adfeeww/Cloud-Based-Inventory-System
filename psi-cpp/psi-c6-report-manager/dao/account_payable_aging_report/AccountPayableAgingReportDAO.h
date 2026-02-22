#pragma once
#ifndef ACCOUNT_PAYABLE_AGING_REPORT_DAO_H
#define ACCOUNT_PAYABLE_AGING_REPORT_DAO_H

#include "BaseDAO.h"
#include "../../domain/do/account_payable_aging_report/AccountPayableAgingReportDO.h"
#include "../../domain/query/account_payable_aging_report/AccountPayableAgingReportQuery.h"

/**
 * 应付款明细表数据库操作实现
 */
class AccountPayableAgingReportDAO : public BaseDAO
{
public:
	//统计数据条数
	//uint64_t count(const AccountPayableAgingReportQuery::Wrapper& query);
	// 分页查询数据
	std::list<AccountPayableAgingReportViewDOPtr> selectWithPage(const AccountPayableAgingReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize);
};

#endif // !ACCOUNT_PAYABLE_AGING_REPORT_DAO_H