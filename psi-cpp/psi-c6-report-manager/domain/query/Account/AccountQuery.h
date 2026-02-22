#pragma once
#ifndef _GOODSQUERY_H_
#define _GOODSQUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class AccountQuery : public PageQuery
{
	DTO_INIT(AccountQuery, PageQuery);
	// 昵称
	API_DTO_FIELD_DEFAULT(String, nickname, ZH_WORDS_GETTER("Account.field.nickname"));
	//客户类别
	API_DTO_FIELD_DEFAULT(String, customerType, ZH_WORDS_GETTER("Account.field.customerType"));
	//单据开始日期
	API_DTO_FIELD_DEFAULT(String, startDate, ZH_WORDS_GETTER("Account.field.startDate"));
	//单据结束日期
	API_DTO_FIELD_DEFAULT(String, endDate, ZH_WORDS_GETTER("Account.field.endDate"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_GOODSQUERY_H_