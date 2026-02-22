#pragma once

#ifndef _EXTRYINFODO_
#define _EXTRYINFODO_

#include "../DoInclude.h"

// 其它出库单详情
class ExtryInfoDO : public BaseDO
{
	MYSQL_SYNTHESIZE(string, id, Id);                    // 主键ID
	MYSQL_SYNTHESIZE(string, pid, Pid);                  // 所属ID
	MYSQL_SYNTHESIZE(string, goods, Goods);              // 所属商品
	MYSQL_SYNTHESIZE(string, attr, Attr);                // 辅助属性
	MYSQL_SYNTHESIZE(string, unit, Unit);                // 单位
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);      // 仓库
	MYSQL_SYNTHESIZE(string, batch, Batch);              // 批次号
	MYSQL_SYNTHESIZE(string, mfd, Mfd);                  // 生产日期
	MYSQL_SYNTHESIZE(double, price, Price);              // 成本
	MYSQL_SYNTHESIZE(double, nums, Nums);                // 数量
	MYSQL_SYNTHESIZE(string, serial, Serial);            // 序列号
	MYSQL_SYNTHESIZE(double, total, Total);              // 总成本
	MYSQL_SYNTHESIZE(string, data, Data);                // 备注信息

public:
	ExtryInfoDO() : BaseDO("extry_info")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("pid", "s", pid);
		MYSQL_ADD_FIELD("goods", "s", goods);
		MYSQL_ADD_FIELD("attr", "s", attr);
		MYSQL_ADD_FIELD("unit", "s", unit);
		MYSQL_ADD_FIELD("warehouse", "s", warehouse);
		MYSQL_ADD_FIELD("batch", "s", batch);
		MYSQL_ADD_FIELD("mfd", "s", mfd);
		MYSQL_ADD_FIELD("price", "d", price);
		MYSQL_ADD_FIELD("nums", "d", nums);
		MYSQL_ADD_FIELD("serial", "s", serial);
		MYSQL_ADD_FIELD("total", "d", total);
		MYSQL_ADD_FIELD("data", "s", data);
	}
};

#endif // !_EXTRYINFODO_
