#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2025/10/18 19:19:32

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

	  https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _CUSTOMERCONTROLLER_H_
#define _CUSTOMERCONTROLLER_H_

#include "ApiHelper.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/GoodsQuery.h"
#include "domain/vo/CustomerVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("cus.tag")

class CustomerController : public oatpp::web::server::api::ApiController
{
	// 定义控制器访问入口
	API_ACCESS_DECLARE(CustomerController);
public: // 定义接口

	// 查询所有客户接口描述
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("cus.query-all.summary"), queryAllCus, CustomerQuery, CustomerListPageJsonVO::Wrapper, API_TAG);
	// 查询所有客户接口端点
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/cus", queryAllCus, CustomerQuery, executeQueryAll(query));

	// 获取客户详细信息接口描述
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("cus.query-one.summary"), queryOneCus, CustomerDetailJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "id", ZH_WORDS_GETTER("cus.field.id"), "ae65c714d48d4f34b52479f5482c0edd", true);
	);
	// 获取客户详细信息接口端点
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/cus/detail", queryOneCus, QUERY(String, id), executeQueryOne(id));

    // 添加客户接口描述
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("cus.add.summary"), addCus, StringJsonVO::Wrapper, API_TAG);
	// 添加客户接口端点
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/cus", addCus, BODY_DTO(CustomerAddDTO::Wrapper, dto), executeAdd(dto));
	
	// 修改客户接口描述
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("cus.modify.summary"), modifyCus, StringJsonVO::Wrapper, API_TAG);
	// 修改客户接口端点
	API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/cus", modifyCus, BODY_DTO(CustomerDetailDTO::Wrapper, dto), executeModify(dto));

	// 删除客户接口描述
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("cus.delete.summary"), removeCus, ListJsonVO<String>::Wrapper, API_TAG);
	// 删除客户接口端点
	API_HANDLER_ENDPOINT_AUTH(API_M_DEL, "/cus", removeCus, BODY_DTO(List<String>, ids), execRemove(ids));

private: // 定义接口执行函数
	// 查询所有客户
	CustomerListPageJsonVO::Wrapper executeQueryAll(const CustomerQuery::Wrapper& query);
    // 获取客户详细信息
    CustomerDetailJsonVO::Wrapper executeQueryOne(const String& id);
	// 添加客户
    StringJsonVO::Wrapper executeAdd(const CustomerAddDTO::Wrapper& dto);
	// 修改客户
    StringJsonVO::Wrapper executeModify(const CustomerDetailDTO::Wrapper& dto);
	// 删除客户
    ListJsonVO<String>::Wrapper execRemove(const List<String> ids);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_CUSTOMERCONTROLLER_H_