#pragma once
#ifndef _CUSTOMERVO_H_
#define _CUSTOMERVO_H_

#include "../../GlobalInclude.h"
#include"../../dto/Account/AccountDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class AccountListJsonVO : public oatpp::DTO
{
	DTO_INIT(AccountListJsonVO, DTO);
};

/**
 * 定义一个用户信息分页传输对象
 */
 /**
  * 定义一个用户信息分页显示JsonVO对象，用于响应给客户端
  */
class AccountPageJsonVO : public JsonVO<AccountPageDTO::Wrapper>
{
	DTO_INIT(AccountPageJsonVO, JsonVO<AccountPageDTO::Wrapper>);
};


#include OATPP_CODEGEN_END(DTO)

#endif // !_AccountVO_H_