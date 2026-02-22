#pragma once
#ifndef _Account_PartnersDTO_H_
#define _Account_PartnersDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 单个基金DTO
 */
class Account_PartnersDTO : public oatpp::DTO {
	DTO_INIT(Account_PartnersDTO, DTO);

	//单位类型
	API_DTO_FIELD_DEFAULT(String, unitType, ZH_WORDS_GETTER("Account_Partners.field.unitType"));
	//单位名称
	API_DTO_FIELD_DEFAULT(String, unitName, ZH_WORDS_GETTER("Account_Partners.field.unitName"));
	//单位编号
	API_DTO_FIELD_DEFAULT(String, unitCode, ZH_WORDS_GETTER("Account_Partners.field.unitCode"));
	//应收款余额
	API_DTO_FIELD_DEFAULT(String, receivableBalance, ZH_WORDS_GETTER("Account_Partners.field.receivableBalance"));
	//应付款余额
	API_DTO_FIELD_DEFAULT(String, payableBalance, ZH_WORDS_GETTER("Account_Partners.field.payableBalance"));

};



/**
 * 分页 DTO，使用 Account_PartnersDTO::Wrapper
 */
class Account_PartnersPageDTO : public PageDTO<Account_PartnersDTO::Wrapper> {
	DTO_INIT(Account_PartnersPageDTO, PageDTO<Account_PartnersDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // _Account_PartnersDTO_H_