#pragma once
#ifndef _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_QUERY_
#define _ACCOUNTS_RECEIVABLE_DETAIL_REPORT_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/*
应收账款明细表导出对象（导出所需的字段暂时定为查询所需字段）
*/
class AccountsReceivableDetailReportQuery : public PageQuery
{
	DTO_INIT(AccountsReceivableDetailReportQuery, PageQuery);

	//1客户 名称
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.customer");
	}
	//2客户类型（0:全部客户|1:欠款客户）默认0或其它值查全部客户，选择序号int
	DTO_FIELD(Int32, custType);
	DTO_FIELD_INFO(custType) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.custType");
	}
	//3单据开始时间
	DTO_FIELD(String, startTime);
	DTO_FIELD_INFO(startTime) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.startTime");
	}
	//4单据结束时间
	DTO_FIELD(String, endTime);
	DTO_FIELD_INFO(endTime) {
		info->description = ZH_WORDS_GETTER("accounts_receivable_detail_report.imy.endTime");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif //_ACCOUNTS_RECEIVABLE_DETAIL_REPORT_QUERY_