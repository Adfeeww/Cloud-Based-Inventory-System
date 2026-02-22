#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:52:32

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
#ifndef _WAREHOUSE_DO_
#define _WAREHOUSE_DO_
#include "../DoInclude.h"

/**
 * 仓库表数据库实体类
 */
class WarehouseDO : public BaseDO
{
	// 唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	// 仓库名称
	MYSQL_SYNTHESIZE(string, name, Name);
	// 仓库编号
	MYSQL_SYNTHESIZE(string, number, Number);
	// 所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	// 联系人员
	MYSQL_SYNTHESIZE(string, contacts, Contacts);
	// 联系电话
	MYSQL_SYNTHESIZE(string, tel, Tel);
	// 仓库地址
	MYSQL_SYNTHESIZE(string, add, Add);
	// 备注信息
	MYSQL_SYNTHESIZE(string, data, Data);
public:
	WarehouseDO() : BaseDO("warehouse")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD("number", "s", number);
		MYSQL_ADD_FIELD("frame", "s", frame);
		MYSQL_ADD_FIELD("contacts", "s", contacts);
		MYSQL_ADD_FIELD("tel", "s", tel);
		MYSQL_ADD_FIELD("add", "s", add);
		MYSQL_ADD_FIELD("data", "s", data);
	}
};

// 给WarehouseDO智能指针设定一个别名方便使用
typedef std::shared_ptr<WarehouseDO> PtrWarehouseDO;
#endif // !_WAREHOUSE_DO_