#pragma once

#ifndef _CASH_BANK_LIST_SERVICE_
#define _CASH_BANK_LIST_SERVICE_
#include "domain/vo/cash_bank_list/CashBankListVO.h"
#include "domain/query/cash_bank_list/CashBankListQuery.h"
#include "domain/dto/cash_bank_list/CashBankListDTO.h"

/**
 * 示例服务实现，演示基础的示例服务实现
 */
class CashBankListService
{
public:
	// 分页查询所有数据
	CashBankListPageDTO::Wrapper listAll(const CashBankListQuery::Wrapper& query);
};

#endif // !_CASH_BANK_LIST_SERVICE_