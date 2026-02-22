#pragma once
#ifndef _ROOM_DO_H_
#define _ROOM_DO_H_

#include "../DoInclude.h"

/**
 * 仓储信息DO
 */

class RoomDO : public BaseDO
{
	// 仓储信息唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	// 所属仓库
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	// 所属商品
	MYSQL_SYNTHESIZE(string, goods, Goods);
	// 辅助属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	// 库存数量
	MYSQL_SYNTHESIZE(int, nums, Nums);

public:
	RoomDO("room") : BaseDO("room")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时非NULL的字段
		MYSQL_ADD_FIELD_NULLABLE("warehouse", "s", warehouse, false);
		MYSQL_ADD_FIELD_NULLABLE("goods", "s", goods, false);
		MYSQL_ADD_FIELD_NULLABLE("nums", "i", nums, false);

		// 建表时允许为NULL的字段
		MYSQL_ADD_FIELD_NULLABLE("attr", "s", attr, false);
	}
};

typedef std::shared_ptr<RoomDO> PtrRoomDO;

#endif // !_ROOM_DO_H_