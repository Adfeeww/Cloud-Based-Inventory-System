#pragma once

#ifndef _CASH_BANK_LIST_DAO_
#define _CASH_BANK_LIST_DAO_
#include "BaseDAO.h"
#include "../../domain/do/cash_bank_list/CashBankListDO.h"
#include "../../domain/query/cash_bank_list/CashBankListQuery.h"

/**
 * 采购汇总表数据库操作实现
 */
class CashBankListDAO : public BaseDAO
{
private:
	inline std::string queryConditionBuilder(const CashBankListQuery::Wrapper& query, SqlParams& params);
public:
	// 统计数据条数
	uint64_t count(const CashBankListQuery::Wrapper& query);
	// 分页查询数据
	std::list<CashBankListViewDO> selectWithPage(const CashBankListQuery::Wrapper& query);
};
#endif // !_CASH_BANK_LIST_DAO_


