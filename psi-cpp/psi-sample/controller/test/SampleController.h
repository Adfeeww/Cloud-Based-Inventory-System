#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2025/10/13 21:38:24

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
#ifndef _SAMPLECONTROLLER_H_
#define _SAMPLECONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/PageQuery.h"
#include "../../Macros.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class SampleController : public oatpp::web::server::api::ApiController
{
	// 定义控制器访问入口
	API_ACCESS_DECLARE(SampleController);
public:
	// 定义描述
	ENDPOINT_INFO(querySample) {
		info->summary = ZH_WORDS_GETTER("test.summary");
		API_DEF_ADD_AUTH();
		API_DEF_ADD_RSP_JSON_WRAPPER(StringJsonVO);
		API_DEF_ADD_PAGE_PARAMS();
	}
	// 定义接口
	ENDPOINT(API_M_GET, "/test", querySample, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
		// 解析查询参数
		API_HANDLER_QUERY_PARAM(query, PageQuery, queryParams);
		// 响应结果
		API_HANDLER_RESP_VO(executeQuery(query));
	}
private: // 定义接口执行函数
	StringJsonVO::Wrapper executeQuery(const PageQuery::Wrapper& query) {
		std::cout << query->pageIndex.getValue({}) << " " << query->pageSize.getValue({}) << std::endl;
		auto vo = StringJsonVO::createShared();
		vo->success(ZH_WORDS_GETTER("test.resp"));
		return vo;
	}
};

#include OATPP_CODEGEN_END(ApiController)

#endif // !_SAMPLECONTROLLER_H_