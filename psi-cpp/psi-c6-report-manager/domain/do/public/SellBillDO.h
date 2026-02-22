#pragma once
#ifndef _SELLBILLDO_H_
#define _SELLBILLDO_H_
#include "../DoInclude.h"

/**
 * ÏúÊÛµ¥ºËÏúÏêÇéDO
 */
class SellBillDO :public BaseDO
{
	// ºËÏú¼ÇÂ¼Î¨Ò»±êÊ¶
    MYSQL_SYNTHESIZE(string, id, Id);
	// ËùÊôÏúÊÛµ¥ID£¨¹ØÁªsell.id£©
	MYSQL_SYNTHESIZE(string, pid, Pid);
	// ºËÏúÀàĞÍ£¨ÈçÈ«¶îºËÏú¡¢²¿·ÖºËÏú¡¢Ô¤ÊÕ¿îºËÏú£©
	MYSQL_SYNTHESIZE(string, type, Type);
	// ¹ØÁªµ¥¾İID£¨ÈçÊÕ¿îµ¥¡¢Ô¤ÊÕ¿îµ¥£©
	MYSQL_SYNTHESIZE(string, source, Source);
	// ºËÏúÊ±¼ä
	MYSQL_SYNTHESIZE(string, time, Time);
	// ºËÏú½ğ¶î£¨±¾´ÎÊÕ¿îºËÏú½ğ¶î£©
    MYSQL_SYNTHESIZE(double, money, Money);
    // ºËÏú×´Ì¬
    MYSQL_SYNTHESIZE(int, writeOff, WriteOff);

public:
	SellBillDO("sell_bill") : BaseDO("sell_bill")
    {
		// Ö÷¼ü×Ö¶Î£¨·Ç¿Õ+Ö÷¼ü£©
        MYSQL_ADD_FIELD_PK("id", "s", id);
		// ½¨±íÊ±ËùÓĞ×Ö¶Î¾ùÎª NOT NULL£¨__NULL_ABLE__=false£©
		MYSQL_ADD_FIELD_NULLABLE("pid", "s", pid, false);
		MYSQL_ADD_FIELD_NULLABLE("type", "s", type, false);
		MYSQL_ADD_FIELD_NULLABLE("source", "s", source, false);
		MYSQL_ADD_FIELD_NULLABLE("time", "dt", time, false);
		MYSQL_ADD_FIELD_NULLABLE("money", "d", money, false);
    }
};
<<<<<<< HEAD
};
typedef std::shared_ptr<SellBillDO> PtrSellBillDO;
#endif // SELL_BILL_DO_H
=======

// ¶¨ÒåÒ»¸öÖÇÄÜÖ¸Õë±ğÃû·½±ãÊ¹ÓÃ
typedef std::shared_ptr<SellBillDO> PtrSellBillDO;

#endif // !_SELLBILLDO_H_
>>>>>>> remotes/origin/c6-v1.0-è€å‡¡å¤«ä¿—å­
