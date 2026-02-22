#pragma once
#ifndef INCOME_STATEMENT_SERVICE_H
#define INCOME_STATEMENT_SERVICE_H

#include "domain/query/income_statement/IncomeStatementQuery.h"
#include "domain/dto/income_statement/IncomeStatementDTO.h"
#include "dao/income_statement/IncomeStatementDAO.h"
#include "dao/income_statement/IncomeStatementMapper.h"
#include "domain/do/income_statement/IncomeStatementDO.h"
class IncomeStatementService
{
public:
	// 返回分页 DTO（声明必须与 .cpp 定义完全一致）
	IncomeStatementPageDTO::Wrapper listAll(const IncomeStatementQuery::Wrapper& query);
};

#endif // INCOME_STATEMENT_SERVICE_H