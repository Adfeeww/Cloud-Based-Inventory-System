#pragma once
#ifndef SALES_INCOME_STATEMENT_SERVICE_H
#define SALES_INCOME_STATEMENT_SERVICE_H

#include "domain/query/sales_income_statement/SalesIncomeStatementQuery.h"
#include "domain/dto/sales_income_statement/SalesIncomeStatementDTO.h"
#include "dao/sales_income_statement/SalesIncomeStatementDAO.h"
#include "dao/sales_income_statement/SalesIncomeStatementMapper.h"
#include "domain/do/sales_income_statement/SalesIncomeStatementDO.h"
class SalesIncomeStatementService
{
public:
	// 返回分页 DTO（声明必须与 .cpp 定义完全一致）
	SalesIncomeStatementPageDTO::Wrapper listAll(const SalesIncomeStatementQuery::Wrapper& query);
};

#endif // SALES_INCOME_STATEMENT_SERVICE_H