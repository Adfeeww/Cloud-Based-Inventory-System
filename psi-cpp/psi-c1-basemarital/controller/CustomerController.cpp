/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2025/10/18 19:19:40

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
#include "stdafx.h"
#include "CustomerController.h"

CustomerListPageJsonVO::Wrapper CustomerController::executeQueryAll(const CustomerQuery::Wrapper& query)
{
	return{};
}

CustomerDetailJsonVO::Wrapper CustomerController::executeQueryOne(const String& id)
{
	return {};
}

StringJsonVO::Wrapper CustomerController::executeAdd(const CustomerAddDTO::Wrapper& dto)
{
	return {};
}

StringJsonVO::Wrapper CustomerController::executeModify(const CustomerDetailDTO::Wrapper& dto)
{
	return {};
}

ListJsonVO<oatpp::web::server::api::ApiController::String>::Wrapper CustomerController::execRemove(const List<String> ids)
{
	return {};
}
