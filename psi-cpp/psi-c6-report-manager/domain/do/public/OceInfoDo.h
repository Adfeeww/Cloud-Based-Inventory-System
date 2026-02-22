#pragma once
#pragma once
#ifndef _OCEINFO_DO_
#define _OCEINFO_DO_
#include "../DoInclude.h"

/**
 * 其他支出单详情数据对象
 */
class OceInfoDO : public BaseDO
{
	// ID
	MYSQL_SYNTHESIZE(string, id, Id);
	// 所属ID
	MYSQL_SYNTHESIZE(string, pid, Pid);
	// 所属费用
	MYSQL_SYNTHESIZE(string, source, Source);
	// 收支类型
	MYSQL_SYNTHESIZE(string, iet, iet);
	// 结算金额
	MYSQL_SYNTHESIZE(double, money, Money);
	// 备注信息
	MYSQL_SYNTHESIZE(string, data, Data);
public:
	OceInfoDO() : BaseDO("oce_info")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("pid", "s", pid);
		MYSQL_ADD_FIELD("source", "s", source);
		MYSQL_ADD_FIELD("iet", "s", iet);
		MYSQL_ADD_FIELD("money", "d", money);
		MYSQL_ADD_FIELD("data", "s", data);
	}
};

// 为OceInfoDO对象指针设定一个别名
typedef std::shared_ptr<OceInfoDO> PtrOceInfoDO;
#endif // !_OCEINFO_DO_#pragma once
