#pragma once
#ifndef USER_DO_H
#define USER_DO_H

#include "../DoInclude.h"

class UserDO : public BaseDO
{
    // Ö÷¼üID
    MYSQL_SYNTHESIZE(string, id, Id);
    // ÓÃ»§ĞÕÃû
    MYSQL_SYNTHESIZE(string, name, Name);

public:
    UserDO() : BaseDO("user")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
        MYSQL_ADD_FIELD("name", "s", name);  // ÖÆµ¥ÈËĞÕÃû
    }
};
<<<<<<< HEAD
typedef std::shared_ptr<UserDO> PtrUserDO;
=======

>>>>>>> remotes/origin/c6-v1.0-è€å‡¡å¤«ä¿—å­
#endif // USER_DO_H