#pragma once
#pragma once
#ifndef _OMYINFO_DO_
#define _OMYINFO_DO_
#include "../DoInclude.h"

/**
 * 付款单详情数据对象
 */
class OmyInfoDO : public BaseDO
{
	// ID
	MYSQL_SYNTHESIZE(string, id, Id);
	// 所属ID
	MYSQL_SYNTHESIZE(string, pid, Pid);
	// 结算账户
	MYSQL_SYNTHESIZE(string, account, Account);
	// 结算金额
	MYSQL_SYNTHESIZE(double, money, Money);
	// 结算号
	MYSQL_SYNTHESIZE(string, settle, Settle);
	// 备注信息
	MYSQL_SYNTHESIZE(string, data, Data);
public:
	OmyInfoDO() : BaseDO("omy_info")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("pid", "s", pid);
		MYSQL_ADD_FIELD("account", "s", acount);
		MYSQL_ADD_FIELD("money", "d", money);
		MYSQL_ADD_FIELD("settle", "s", settle);
		MYSQL_ADD_FIELD("data", "s", data);
	}
};

// 为OmyInfoDO对象指针设定一个别名
typedef std::shared_ptr<OmyInfoDO> PtrOmyInfoDO;
#endif // !_OMYINFO_DO_#pragma once
