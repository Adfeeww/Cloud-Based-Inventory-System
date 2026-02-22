#pragma once
#ifndef _GOODSQUERY_H_1
#define _GOODSQUERY_H_1

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class Account_PartnersQuery : public PageQuery
{
	DTO_INIT(Account_PartnersQuery, PageQuery);
	//单位名称
	API_DTO_FIELD_DEFAULT(String, unitName, ZH_WORDS_GETTER("Account_Partners.field.unitName"));
	//单位编号
	API_DTO_FIELD_DEFAULT(String, unitCode, ZH_WORDS_GETTER("Account_Partners.field.unitCode"));
	//单位类型
	API_DTO_FIELD_DEFAULT(String, unitType, ZH_WORDS_GETTER("Account_Partners.field.unitType"));
	//备注信息
	API_DTO_FIELD_DEFAULT(String, remarks, ZH_WORDS_GETTER("Account_Partners.field.remarks"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_GOODSQUERY_H_1
