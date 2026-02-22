#pragma once
#ifndef _AccountDTO_H_
#define _AccountDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 单个基金 DTO
 */
class AccountDTO : public oatpp::DTO {
	DTO_INIT(AccountDTO, DTO);

	// 客户
	API_DTO_FIELD_DEFAULT(String, customerName, ZH_WORDS_GETTER("Account.field.customerName"));
	// 单据类型
	API_DTO_FIELD_DEFAULT(String, documentType, ZH_WORDS_GETTER("Account.field.documentType"));
	// 所属组织
	API_DTO_FIELD_DEFAULT(String, organization, ZH_WORDS_GETTER("Account.field.organization"));
	// 单据时间
	API_DTO_FIELD_DEFAULT(String, documentDate, ZH_WORDS_GETTER("Account.field.documentDate"));
	// 单据编号
	API_DTO_FIELD_DEFAULT(String, documentNumber, ZH_WORDS_GETTER("Account.field.documentNumber"));

};



/**
 * 分页 DTO，使用 AccountDTO::Wrapper
 */
class AccountPageDTO : public PageDTO<AccountDTO::Wrapper> {
	DTO_INIT(AccountPageDTO, PageDTO<AccountDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // _AccountDTO_H_