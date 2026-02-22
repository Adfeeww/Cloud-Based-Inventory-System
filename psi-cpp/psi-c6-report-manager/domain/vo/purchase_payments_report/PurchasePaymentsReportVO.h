#pragma once
#ifndef _PURCHASE_PAYMENTS_REPORT_VO_
#define _PURCHASE_PAYMENTS_REPORT_VO_

#include "../../GlobalInclude.h"
#include "../../dto/purchase_payments_report/PurchasePaymentsReportDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
商品收发明细表jsonvo，用于响应给客户端的Json对象
*/
class PurchasePaymentsReportVO : public JsonVO<PurchasePaymentsReportDTO::Wrapper>
{
	DTO_INIT(PurchasePaymentsReportVO, JsonVO<PurchasePaymentsReportDTO::Wrapper>);
};
/*
商品收发明细表分页显示JsonVO，用于响应给客户端的Json对象
*/
class PurchasePaymentsReportPageVO : public JsonVO<PurchasePaymentsReportPageDTO::Wrapper>
{
	DTO_INIT(PurchasePaymentsReportPageVO, JsonVO<PurchasePaymentsReportPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_PURCHASE_PAYMENTS_REPORT_VO_