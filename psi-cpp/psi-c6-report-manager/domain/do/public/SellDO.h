#pragma once
#ifndef _SELLDO_H_
#define _SELLDO_H_
#include "../DoInclude.h"

/**
 * ÏúÊÛµ¥DO
 */
class SellDO :public BaseDO
{
	// ÏúÊÛµ¥Î¨Ò»±êÊ¶
    MYSQL_SYNTHESIZE(string, id, Id);
	// ¹ØÁªµ¥¾İ£¨SOR£©
	MYSQL_SYNTHESIZE(string, source, Source);
	// ËùÊô×éÖ¯
	MYSQL_SYNTHESIZE(string, frame, Frame);
    // ¿Í»§ID
	MYSQL_SYNTHESIZE(string, customer, Customer);
	// µ¥¾İÊ±¼ä
	MYSQL_SYNTHESIZE(string, time, Time);
    // µ¥¾İ±àºÅ
    MYSQL_SYNTHESIZE(string, number, Number);
	// µ¥¾İ½ğ¶î£¨Î´¿Û¼õÕÛ¿Û¡¢Ë°·ÑÇ°£©
    MYSQL_SYNTHESIZE(double, total, Total);
	// Êµ¼Ê½ğ¶î£¨¿Û¼õÕÛ¿Ûºó£©
    MYSQL_SYNTHESIZE(double, actual, Actual);
	// ÊµÊÕ½ğ¶î£¨¿Í»§Êµ¼ÊÖ§¸¶£©
	MYSQL_SYNTHESIZE(double, money, Money);
	// µ¥¾İ·ÑÓÃ£¨¶îÍâ·ÑÓÃÈçÔË·Ñ¡¢ÊÖĞø·Ñ£©
    MYSQL_SYNTHESIZE(double, cost, Cost);
	// ½áËãÕË»§ID
	MYSQL_SYNTHESIZE(string, account, Account);
	// ¹ØÁªÈËÔ±ID£¨ÈçÏúÊÛÔ±£©
	MYSQL_SYNTHESIZE(string, people, People);
	// ÎïÁ÷ĞÅÏ¢£¨JSON¸ñÊ½£©
	MYSQL_SYNTHESIZE(string, logistics, Logistics);
	// µ¥¾İ¸½¼ş£¨¸½¼şIDÁĞ±í£©
	MYSQL_SYNTHESIZE(string, file, File);
    // ±¸×¢ĞÅÏ¢
    MYSQL_SYNTHESIZE(string, data, Data);
	// À©Õ¹ĞÅÏ¢£¨JSON¸ñÊ½£©
	MYSQL_SYNTHESIZE(string, more, More);
	// ÉóºË×´Ì¬[0:Î´ÉóºË|1:ÒÑÉóºË]
	MYSQL_SYNTHESIZE(int, examine, Examine);
	// ºËÏú×´Ì¬[0:Î´ºËÏú|1:²¿·ÖºËÏú|2:ÒÑºËÏú]
	MYSQL_SYNTHESIZE(int, nucleus, Nucleus);
	// ·ÑÓÃ×´Ì¬[0:Î´½áËã|1:²¿·Ö½áËã|2:ÒÑ½áËã|3:ÎŞĞè½áËã]
	MYSQL_SYNTHESIZE(int, cse, Cse);
	// ·¢Æ±×´Ì¬[0:Î´¿ªÆ±|1:²¿·Ö¿ªÆ±|2:ÒÑ¿ªÆ±|3:ÎŞĞè¿ª¾ß]
	MYSQL_SYNTHESIZE(int, invoice, Invoice);
	// ºË¶Ô×´Ì¬[0:Î´ºË¶Ô|1:ÒÑºË¶Ô]
	MYSQL_SYNTHESIZE(int, check, Check);
	// ÖÆµ¥ÈËID
	MYSQL_SYNTHESIZE(string, user, User);

public:
	SellDO("sell") : BaseDO("sell")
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
typedef std::shared_ptr<SellDO> PtrSellDO;
#endif // SELL_DO_H
=======

// ¶¨ÒåÒ»¸öÖÇÄÜÖ¸Õë±ğÃû·½±ãÊ¹ÓÃ
typedef std::shared_ptr<SellDO> PtrSellDO;

#endif // !_SELLDO_H_
>>>>>>> remotes/origin/c6-v1.0-è€å‡¡å¤«ä¿—å­
