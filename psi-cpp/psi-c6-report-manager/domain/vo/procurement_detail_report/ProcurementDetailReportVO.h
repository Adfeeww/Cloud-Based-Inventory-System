#pragma once
#ifndef _SAMPLE_VO1_
#define _SAMPLE_VO1_

#include "../../GlobalInclude.h"
#include "../../dto/procurement_detail_report/ProcurementDetailReportDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
销售明细表jsonvo，用于响应给客户端的Json对象
*/
class ProcurementDetailReportVO : public JsonVO<ProcurementDetailReportDTO::Wrapper>
{
	DTO_INIT(ProcurementDetailReportVO, JsonVO<ProcurementDetailReportDTO::Wrapper>);
};

/*
销售明细表分页jsonvo，用于响应给客户端的Json对象
*/
class ProcurementDetailReportPageVO : public JsonVO<ProcurementDetailReportPageDTO::Wrapper>
{
	DTO_INIT(ProcurementDetailReportPageVO, JsonVO<ProcurementDetailReportPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_SAMPLE_VO_