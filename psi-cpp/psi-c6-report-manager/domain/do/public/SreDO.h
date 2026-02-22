#pragma once
#ifndef _SREDO_H_
#define _SREDO_H_
#include "../DoInclude.h"

/**
 * ÏúÊÛÍË»õµ¥DO
 */
class SreDO :public BaseDO
{
	// ÏúÊÛÍË»õµ¥Î¨Ò»±êÊ¶
    MYSQL_SYNTHESIZE(string, id, Id);
	// ¹ØÁªÏúÊÛµ¥ID£¨SELL£¬¹ØÁªsell.id£©
	MYSQL_SYNTHESIZE(string, source, Source);
	// ËùÊô×éÖ¯
	MYSQL_SYNTHESIZE(string, frame, Frame);
	// ¿Í»§ID£¨ÓëÔ­ÏúÊÛµ¥¿Í»§Ò»ÖÂ£©
	MYSQL_SYNTHESIZE(string, customer, Customer);
	// ÍË»õµ¥Ê±¼ä
	MYSQL_SYNTHESIZE(string, time, Time);
    // ÍË»õµ¥±àºÅ
    MYSQL_SYNTHESIZE(string, number, Number);
	// µ¥¾İ½ğ¶î£¨ÍË»õÉÌÆ·×Ü½ğ¶î£¬²»º¬Ë°£©
    MYSQL_SYNTHESIZE(double, total, Total);
	// Êµ¼Ê½ğ¶î£¨¿Û¼õÕÛ¿ÛºóÓ¦ÍË½ğ¶î£©
    MYSQL_SYNTHESIZE(double, actual, Actual);
	// Êµ¸¶½ğ¶î£¨Êµ¼ÊÍË¸ø¿Í»§µÄ½ğ¶î£©
	MYSQL_SYNTHESIZE(double, money, Money);
	// µ¥¾İ·ÑÓÃ£¨ÍË»õÎïÁ÷·Ñ¡¢ÊÖĞø·ÑµÈ£©
    MYSQL_SYNTHESIZE(double, cost, Cost);
	// ½áËãÕË»§ID£¨ÍË¿îÕË»§£©
	MYSQL_SYNTHESIZE(string, account, Account);
	// ¹ØÁªÈËÔ±ID£¨ÈçÏúÊÛÔ±¡¢ÊÛºó¶Ô½ÓÈË£©
	MYSQL_SYNTHESIZE(string, people, People);
	// ÎïÁ÷ĞÅÏ¢£¨ÍË»õÎïÁ÷JSON£©
	MYSQL_SYNTHESIZE(string, logistics, Logistics);
	// µ¥¾İ¸½¼ş£¨ÍË»õÆ¾Ö¤/¸½¼şIDÁĞ±í£©
	MYSQL_SYNTHESIZE(string, file, File);
	// ±¸×¢ĞÅÏ¢
	MYSQL_SYNTHESIZE(string, data, Data);
	// À©Õ¹ĞÅÏ¢£¨JSON¸ñÊ½£©
	MYSQL_SYNTHESIZE(string, more, More);
	// ÉóºË×´Ì¬[0:Î´ÉóºË|1:ÒÑÉóºË]
    MYSQL_SYNTHESIZE(int, examine, Examine);
	// ºËÏú×´Ì¬[0:Î´ºËÏú|1:²¿·ÖºËÏú|2:ÒÑºËÏú]£¨ÍË¿îºËÏú£©
	MYSQL_SYNTHESIZE(int, nucleus, Nucleus);
	// ·ÑÓÃ×´Ì¬[0:Î´½áËã|1:²¿·Ö½áËã|2:ÒÑ½áËã|3:ÎŞĞè½áËã]£¨ÍË»õ·ÑÓÃ£©
	MYSQL_SYNTHESIZE(int, cse, Cse);
	// ·¢Æ±×´Ì¬[0:Î´¿ªÆ±|1:²¿·Ö¿ªÆ±|2:ÒÑ¿ªÆ±|3:ÎŞĞè¿ª¾ß]£¨ºì³å·¢Æ±£©
	MYSQL_SYNTHESIZE(int, invoice, Invoice);
	// ºË¶Ô×´Ì¬[0:Î´ºË¶Ô|1:ÒÑºË¶Ô]£¨²ÆÎñºË¶ÔÍË¿î£©
	MYSQL_SYNTHESIZE(int, check, Check);
	// ÖÆµ¥ÈËID
	MYSQL_SYNTHESIZE(string, user, User);
public:
	SreDO("sre") : BaseDO("sre")
    {
		// Ö÷¼ü×Ö¶Î£¨·Ç¿Õ+Ö÷¼ü£©
        MYSQL_ADD_FIELD_PK("id", "s", id);
		// ½¨±íÊ± NOT NULL µÄ×Ö¶Î£¨__NULL_ABLE__=false£©
		MYSQL_ADD_FIELD_NULLABLE("frame", "s", frame, false);
		MYSQL_ADD_FIELD_NULLABLE("customer", "s", customer, false);
		MYSQL_ADD_FIELD_NULLABLE("time", "dt", time, false);
		MYSQL_ADD_FIELD_NULLABLE("number", "s", number, false);
		MYSQL_ADD_FIELD_NULLABLE("total", "d", total, false);
		MYSQL_ADD_FIELD_NULLABLE("actual", "d", actual, false);
		MYSQL_ADD_FIELD_NULLABLE("money", "d", money, false);
		MYSQL_ADD_FIELD_NULLABLE("cost", "d", cost, false);
		MYSQL_ADD_FIELD_NULLABLE("examine", "i", examine, false);
		MYSQL_ADD_FIELD_NULLABLE("nucleus", "i", nucleus, false);
		MYSQL_ADD_FIELD_NULLABLE("cse", "i", cse, false);
		MYSQL_ADD_FIELD_NULLABLE("invoice", "i", invoice, false);
		MYSQL_ADD_FIELD_NULLABLE("check", "i", check, false);
		MYSQL_ADD_FIELD_NULLABLE("user", "s", user, false);
		// ½¨±íÊ±ÔÊĞíÎªNULLµÄ×Ö¶Î£¨__NULL_ABLE__=true£©
		MYSQL_ADD_FIELD_NULLABLE("source", "s", source, true);
		MYSQL_ADD_FIELD_NULLABLE("account", "s", account, true);
		MYSQL_ADD_FIELD_NULLABLE("people", "s", people, true);
		MYSQL_ADD_FIELD_NULLABLE("logistics", "s", logistics, true);
		MYSQL_ADD_FIELD_NULLABLE("file", "s", file, true);
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true);
		MYSQL_ADD_FIELD_NULLABLE("more", "s", more, true);
    }
};
<<<<<<< HEAD
typedef std::shared_ptr<SreDO> PtrSreDO;
#endif // SRE_DO_H
=======

// ¶¨ÒåÒ»¸öÖÇÄÜÖ¸Õë±ğÃû·½±ãÊ¹ÓÃ
typedef std::shared_ptr<SreDO> PtrSreDO;

#endif // !_SREDO_H_
>>>>>>> remotes/origin/c6-v1.0-è€å‡¡å¤«ä¿—å­
