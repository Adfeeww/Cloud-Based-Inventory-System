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
#ifndef _SUMMARY_DO_
#define _SUMMARY_DO_
#include "../DoInclude.h"

/**
 *  ’∑¢Õ≥º∆±Ì ˝æ›ø‚ µÃÂ¿‡
 */
class SummaryDO : public BaseDO
{
	// Œ®“ª±Í ∂
    MYSQL_SYNTHESIZE(string, id, Id);
	// ≤÷¥¢œÍ«È
	MYSQL_SYNTHESIZE(string, pid, Pid);
	// µ•æ›¿‡–Õ
    MYSQL_SYNTHESIZE(string, type, Type);
	// À˘ Ùµ•æ›
	MYSQL_SYNTHESIZE(string, class, Class);
	// À˘ ÙœÍ«È
	MYSQL_SYNTHESIZE(string, info, Info);
	// µ•æ› ±º‰
	MYSQL_SYNTHESIZE(string, time, Time);
	// À˘ Ù…Ã∆∑
	MYSQL_SYNTHESIZE(string, goods, Goods);
	// ∏®÷˙ Ù–‘
	MYSQL_SYNTHESIZE(string, attr, Attr);
	// À˘ Ù≤÷ø‚
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	// ≈˙¥Œ
	MYSQL_SYNTHESIZE(string, batch, Batch);
	// …˙≤˙»’∆⁄
	MYSQL_SYNTHESIZE(string, mfd, Mfd);
	// –Ú¡–∫≈
	MYSQL_SYNTHESIZE(string, serial, Serial);
	// ∑ΩœÚ[0:≥ˆ|1:»Î]
	MYSQL_SYNTHESIZE(int, direction, Direction);
	// ª˘¥°µ•º€
	MYSQL_SYNTHESIZE(double, price, Price);
	// ª˘¥° ˝¡ø
	MYSQL_SYNTHESIZE(double, nums, Nums);
	// µ•Œª≥…±æ
	MYSQL_SYNTHESIZE(double, uct, Uct);
	// ª˘¥°≥…±æ
    MYSQL_SYNTHESIZE(double, bct, Bct);
	// Ω·¥Ê◊È
	MYSQL_SYNTHESIZE(string, exist, Exist);
	// Ω·”‡◊È
	MYSQL_SYNTHESIZE(string, balance, Balance);
	// œ»Ω¯œ»≥ˆ
	MYSQL_SYNTHESIZE(double, handle, Handle);
public:
    SummaryDO() : BaseDO("summary")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("pid", "s", pid);
		MYSQL_ADD_FIELD("type", "s", type);
		MYSQL_ADD_FIELD("class", "s", class);
		MYSQL_ADD_FIELD("info", "s", info);
		MYSQL_ADD_FIELD("time", "s", time);
		MYSQL_ADD_FIELD("goods", "s", goods);
		MYSQL_ADD_FIELD("attr", "s", attr);
		MYSQL_ADD_FIELD("warehouse", "s", warehouse);
		MYSQL_ADD_FIELD("batch", "s", batch);
		MYSQL_ADD_FIELD("mfd", "s", mfd);
		MYSQL_ADD_FIELD("serial", "s", serial);
		MYSQL_ADD_FIELD("direction", "i", direction);
		MYSQL_ADD_FIELD("price", "d", price);
		MYSQL_ADD_FIELD("nums", "d", nums);
		MYSQL_ADD_FIELD("uct", "d", uct);
		MYSQL_ADD_FIELD("bct", "d", bct);
		MYSQL_ADD_FIELD("exist", "s", exist);
		MYSQL_ADD_FIELD("balance", "s", balance);
		MYSQL_ADD_FIELD("handle", "d", handle);
    }
};
<<<<<<< HEAD
typedef std::shared_ptr<SummaryDO> PtrSummaryDO;
#endif // SUMMARY_DO_H
=======

// ∏¯SummaryDO÷«ƒ‹÷∏’Î…Ë∂®“ª∏ˆ±√˚∑Ω±„ π”√
typedef std::shared_ptr<SummaryDO> PtrSummaryDO;
#endif // !_SUMMARY_DO_
>>>>>>> remotes/origin/c6-v1.0-ËÄÅÂá°Â§´‰øóÂ≠ê
