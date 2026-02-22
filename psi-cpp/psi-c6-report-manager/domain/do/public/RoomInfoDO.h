#pragma once
#ifndef _ROOM_INFO_DO_H_
#define _ROOM_INFO_DO_H_

#include "../DoInclude.h"

/**
 * 仓储详情DO
 */

class RoomInfoDO : public BaseDO
{
	// 仓储详情唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	// 所属仓储
	MYSQL_SYNTHESIZE(string, pid, Pid);
	// 单据类型
	MYSQL_SYNTHESIZE(string, type, Type);
	// 所属类
	MYSQL_SYNTHESIZE(string, class, Class);
	// 所属详情
	MYSQL_SYNTHESIZE(string, info, Info);
	// 单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	// 方向[0:出|1:入]
	MYSQL_SYNTHESIZE(int, direction, Direction);
	// 基础单价
	MYSQL_SYNTHESIZE(int, price, Price);
	// 基础数量
	MYSQL_SYNTHESIZE(int, nums, Nums);

public:
	RoomInfoDO("room_info") : BaseDO("room_info")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时非NULL的字段
		MYSQL_ADD_FIELD_NULLABLE("pid", "s", pid, false);
		MYSQL_ADD_FIELD_NULLABLE("type", "s", type, false);
		MYSQL_ADD_FIELD_NULLABLE("class", "s", class, false);
		MYSQL_ADD_FIELD_NULLABLE("info", "s", info, false);
		MYSQL_ADD_FIELD_NULLABLE("time", "s", time, false);
		MYSQL_ADD_FIELD_NULLABLE("direction", "i", direction, false);
		MYSQL_ADD_FIELD_NULLABLE("price", "i", price, false);
		MYSQL_ADD_FIELD_NULLABLE("nums", "i", nums, false);
	}
};

typedef std::shared_ptr<RoomInfoDO> PtrRoomInfoDO;

#endif // !_ROOM_INFO_DO_H_