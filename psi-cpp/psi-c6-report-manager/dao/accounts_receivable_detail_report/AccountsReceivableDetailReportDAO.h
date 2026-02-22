#pragma once

#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DAO_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DAO_
#include "BaseDAO.h"
#include "../../domain/do/accounts_receivable_detail_report/AccountsReceivableDetailReportDO.h"
#include "../../domain/query/accounts_receivable_detail_report/AccountsReceivableDetailReportQuery.h"

/**
 * 应收账款明细表数据库操作实现
 */
class AccountsReceivableDetailReportDAO : public BaseDAO
{
private:
	//************************************
	// Method:      queryConditionBuilder
	// FullName:    AccountsReceivableDetailReportDAO::queryConditionBuilder
	// Access:      private 
	// Returns:     std::string 返回条件SQL语句，即WHERE部分的语句
	// Parameter:   const AccountsReceivableDetailReportQuery::Wrapper& query 查询数据对象
	// Parameter:   SqlParams& params 存放查询数据的参数对象
	// Description: 查询条件构建器，根据AccountsReceivableDetailReportQuery对象动态构建查询条件相关参数
	//************************************
	inline std::string queryConditionBuilder(const AccountsReceivableDetailReportQuery::Wrapper& query, SqlParams& params);
public:
	// 统计数据条数
	uint64_t count(const AccountsReceivableDetailReportQuery::Wrapper& query);
	// 条件分页查询数据
	std::list<AccountsReceivableDetailReportViewDO> selectWithPage(const AccountsReceivableDetailReportQuery::Wrapper& query);

};
#endif // _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_DAO_
