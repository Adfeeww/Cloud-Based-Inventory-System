#pragma once

#ifndef _PROCUREMENT_SUMMARY_LIST_VO_
#define _PROCUREMENT_SUMMARY_LIST_VO_

#include "../../GlobalInclude.h"
#include "../../dto/procurement_summary_list/ProcurementSummaryListDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 采购汇总表显示 JsonVO，用于响应给客户端的 Json 对象
class ProcurementSummaryListJsonVO : public JsonVO<ProcurementSummaryListDTO::Wrapper>
{
    DTO_INIT(ProcurementSummaryListJsonVO, JsonVO<ProcurementSummaryListDTO::Wrapper>);
};

// 采购汇总表分页显示 JsonVO，用于响应给客户端的 Json 对象
class ProcurementSummaryListPageJsonVO : public JsonVO<ProcurementSummaryListPageDTO::Wrapper>
{
    DTO_INIT(ProcurementSummaryListPageJsonVO, JsonVO<ProcurementSummaryListPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_PROCUREMENT_SUMMARY_LIST_VO_