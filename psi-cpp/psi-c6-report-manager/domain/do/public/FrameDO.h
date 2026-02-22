#pragma once
#ifndef FRAME_DO_H
#define FRAME_DO_H

#ifndef _FRAMEDO_
#define _FRAMEDO_

#include "../DoInclude.h"

// ×éÖ¯»ú¹¹
class FrameDO : public BaseDO
{
	MYSQL_SYNTHESIZE(string, id, Id);                    // Ö÷¼üID
	MYSQL_SYNTHESIZE(string, pid, Pid);                  // ËùÊôID
	MYSQL_SYNTHESIZE(string, name, Name);                // ×éÖ¯Ãû³Æ
	MYSQL_SYNTHESIZE(int, sort, Sort);                // ×éÖ¯ÅÅĞò
	MYSQL_SYNTHESIZE(string, data, Data);                // ±¸×¢ĞÅÏ¢

public:
    FrameDO() : BaseDO("frame")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("pid", "s", pid);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("data", "s", data);
    }
};
<<<<<<< HEAD
typedef std::shared_ptr<FrameDO> PtrFrameDO;
#endif // FRAME_DO_H
=======

#endif // !_FRAMEDO_
>>>>>>> remotes/origin/c6-v1.0-è€å‡¡å¤«ä¿—å­
