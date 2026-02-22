#pragma once

#ifndef _SALESRECEIPTSTABLESERVICE_
#define _SALESRECEIPTSTABLESERVICE_

#include "domain/vo/sales_receipts_table/SalesReceiptsTableVO.h"
#include "domain/query/sales_receipts_table/SalesReceiptsTableQuery.h"
#include "domain/dto/sales_receipts_table/SalesReceiptsTableDTO.h"

class SalesReceiptsTableService
{
public:
	// 分页查询
	SalesReceiptsTablePageDTO::Wrapper listWithPage(const SalesReceiptsTableQuery::Wrapper& query);
	// 全部查询（下载）
	//SalesReceiptsTablePageDTO::Wrapper listAll(const SalesReceiptsTableQuery::Wrapper& query);
};

#endif // !_SALESRECEIPTSTABLESERVICE_