#pragma once

#ifndef _IET_DO_
#define _IET_DO_
#include "../DoInclude.h"

/**
 * 收支类别表实体类
 */
class IetDO : public BaseDO
{
    // 编号
    MYSQL_SYNTHESIZE(string, id, Id);
    // 类别名称
    MYSQL_SYNTHESIZE(string, name, Name);
    // 收支类型[0:收入:1支出]
    MYSQL_SYNTHESIZE(int, type, Type);
    // 类别排序
    MYSQL_SYNTHESIZE(int, sort, Sort);
    // 备注信息
    MYSQL_SYNTHESIZE(string, data, Data);
public:
    IetDO() : BaseDO("iet")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
        MYSQL_ADD_FIELD("name", "s", name);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("sort", "i", sort);
        MYSQL_ADD_FIELD("data", "s", data);
    }
};

typedef std::shared_ptr<IetDO> PtrIetDO;
#endif // !_IET_DO_