#pragma once
#ifndef _SalesSummaryReport_VO_
#define _SalesSummaryReport_VO_

#include "../../GlobalInclude.h"
#include "../../dto/sales_summary_report/SalesSummaryReportDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
销售汇总表显示jsonvo，用于响应给客户端的Json对象
*/
class SalesSummaryReportVO : public JsonVO<SalesSummaryReportDTO::Wrapper>
{
	DTO_INIT(SalesSummaryReportVO, JsonVO<SalesSummaryReportDTO::Wrapper>);
};

/*
销售汇总表分页显示jsonvo，用于响应给客户端的Json对象
*/
class SalesSummaryReportPageVO : public JsonVO<SalesSummaryReportPageDTO::Wrapper>
{
	DTO_INIT(SalesSummaryReportPageVO, JsonVO<SalesSummaryReportPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_SalesSummaryReport_VO_