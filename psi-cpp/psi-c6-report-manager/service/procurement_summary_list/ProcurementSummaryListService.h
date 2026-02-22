#pragma once

#ifndef _PROCUREMENT_SUMMARY_LIST_SERVICE_
#define _PROCUREMENT_SUMMARY_LIST_SERVICE_
#include "domain/vo/procurement_summary_list/ProcurementSummaryListVO.h"
#include "domain/query/procurement_summary_list/ProcurementSummaryListQuery.h"
#include "domain/dto/procurement_summary_list/ProcurementSummaryListDTO.h"

/**
 * 示例服务实现，演示基础的示例服务实现
 */
class ProcurementSummaryListService
{
public:
	// 分页查询所有数据
	ProcurementSummaryListPageDTO::Wrapper listAll(const ProcurementSummaryListQuery::Wrapper& query);
};

#endif // !_PROCUREMENT_SUMMARY_LIST_SERVICE_