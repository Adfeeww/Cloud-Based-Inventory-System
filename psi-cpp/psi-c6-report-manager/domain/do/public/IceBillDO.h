#pragma once

#ifndef _ICE_BILL_DO_
#define _ICE_BILL_DO_
#include "../DoInclude.h"

/**
 * 其它收入单核销详情表实体类
 */
class IceBillDO : public BaseDO
{
    // 编号
    MYSQL_SYNTHESIZE(string, id, Id);
    // 所属单据
    MYSQL_SYNTHESIZE(string, pid, Pid);
    // 核销类型
    MYSQL_SYNTHESIZE(string, type, Type);
    // 关联单据
    MYSQL_SYNTHESIZE(string, source, Source);
    // 单据时间
    MYSQL_SYNTHESIZE(string, time, Time);
    // 核销金额
    MYSQL_SYNTHESIZE(double, money, Money);
public:
    IceBillDO() : BaseDO("ice_bill")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
        MYSQL_ADD_FIELD("pid", "s", pid);
        MYSQL_ADD_FIELD("type", "s", type);
        MYSQL_ADD_FIELD("source", "s", source);
        MYSQL_ADD_FIELD("time", "s", time);
        MYSQL_ADD_FIELD("money", "d", money);
    }
};

typedef std::shared_ptr<IceBillDO> PtrIceBillDO;
#endif // !_ICE_BILL_DO_