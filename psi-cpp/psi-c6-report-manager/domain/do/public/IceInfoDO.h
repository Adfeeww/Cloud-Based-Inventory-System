#pragma once

#ifndef _ICE_INFO_DO_
#define _ICE_INFO_DO_
#include "../DoInclude.h"

/**
 * 其它收入单详情表实体类
 */
class IceInfoDO : public BaseDO
{
    // 编号
    MYSQL_SYNTHESIZE(string, id, Id);
    // 所属ID
    MYSQL_SYNTHESIZE(string, pid, Pid);
    // 收支类型
    MYSQL_SYNTHESIZE(string, iet, Iet);
    // 结算金额
    MYSQL_SYNTHESIZE(double, money, Money);
    // 备注信息
    MYSQL_SYNTHESIZE(string, data, Data);
public:
    IceInfoDO() : BaseDO("ice_info")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
        MYSQL_ADD_FIELD("pid", "s", pid);
        MYSQL_ADD_FIELD("iet", "s", iet);
        MYSQL_ADD_FIELD("money", "d", money);
        MYSQL_ADD_FIELD("data", "s", data);
    }
};

typedef std::shared_ptr<IceInfoDO> PtrIceInfoDO;
#endif // !_ICE_INFO_DO_