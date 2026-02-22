#pragma once
#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_VO_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_VO_

#include "../../GlobalInclude.h"
#include "../../dto/accounts_receivable_detail_report/AccountsReceivableDetailReportDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
应收账款明细表显示JsonVO，用于响应给客户端的Json对象
*/
class AccountsReceivableDetailReportVO : public JsonVO<AccountsReceivableDetailReportDTO::Wrapper>
{
	DTO_INIT(AccountsReceivableDetailReportVO, JsonVO<AccountsReceivableDetailReportDTO::Wrapper>);
};

/*
应收账款明细表分页显示JsonVO，用于响应给客户端的Json对象
*/
class AccountsReceivableDetailReportPageVO : public JsonVO<AccountsReceivableDetailReportPageDTO::Wrapper>
{
	DTO_INIT(AccountsReceivableDetailReportPageVO, JsonVO<AccountsReceivableDetailReportPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_ACCOUNTS_RECEIVABLE_DETAIL_REPORT_VO_