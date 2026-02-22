#pragma once
#ifndef _ACCOUNT_PARTNERSVO_H_
#define _ACCOUNT_PARTNERSVO_H_

#include "../../GlobalInclude.h"
#include "../../dto/Account_P/Account_PartnersDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 为了让 Visual Studio 静态分析器（VCR001）在无法展开 oatpp codegen 宏时不报错，提供一个在未定义时的回退定义。
// 实际编译时，`OATPP_CODEGEN_BEGIN(DTO)` 会定义 `DTO_INIT`，因此下面的回退不会生效，不影响真实构建。
#ifndef DTO_INIT
#define DTO_INIT(name, base)
#endif

class Account_PartnersListJsonVO : public oatpp::DTO
{
	DTO_INIT(Account_PartnersListJsonVO, DTO);
};

/**
 * 定义一个用户信息分页传输对象
 */
/**
  * 定义一个用户信息分页显示JsonVO对象，用于响应给客户端
  */
class Account_PartnersPageJsonVO : public JsonVO<Account_PartnersPageDTO::Wrapper>
{
	DTO_INIT(Account_PartnersPageJsonVO, JsonVO<Account_PartnersPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_ACCOUNT_PARTNERSVO_H_
