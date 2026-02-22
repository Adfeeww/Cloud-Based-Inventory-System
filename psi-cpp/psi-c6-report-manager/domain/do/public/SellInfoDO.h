#pragma once
<<<<<<< HEAD
#ifndef SELL_INFO_DO_H
#define SELL_INFO_DO_H

#include "../DoInclude.h"

class SellInfoDO : public BaseDO
{
    // Ö÷¼üID
    MYSQL_SYNTHESIZE(string, id, Id);
    // ¹ØÁªÏúÊÛµ¥ID
    MYSQL_SYNTHESIZE(string, sellId, SellId);
    // ÉÌÆ·ID
    MYSQL_SYNTHESIZE(string, goodsId, GoodsId);
    // ÏúÊÛµ¥¼Û
    MYSQL_SYNTHESIZE(double, price, Price);
    // ÏúÊÛÊıÁ¿
    MYSQL_SYNTHESIZE(int, nums, Nums);
    // µ¥Î»³É±¾
    MYSQL_SYNTHESIZE(double, cost, Cost);
    // ÕÛ¿Û¶î
    MYSQL_SYNTHESIZE(double, dsc, Dsc);
    // ÉÌÆ·½ğ¶î
    MYSQL_SYNTHESIZE(double, total, Total);

public:
    SellInfoDO() : BaseDO("sell_info")
    {
		// Ö÷¼ü×Ö¶Î£¨·Ç¿Õ+Ö÷¼ü£©
        MYSQL_ADD_FIELD_PK("id", "s", id);
        MYSQL_ADD_FIELD("sell_id", "s", sellId);   // ¹ØÁªÏúÊÛµ¥
        MYSQL_ADD_FIELD("goods_id", "s", goodsId); // ¹ØÁªÉÌÆ·
        MYSQL_ADD_FIELD("price", "d", price);      // ÏúÊÛµ¥¼Û
        MYSQL_ADD_FIELD("nums", "i", nums);        // ÏúÊÛÊıÁ¿
        MYSQL_ADD_FIELD("cost", "d", cost);        // µ¥Î»³É±¾
        MYSQL_ADD_FIELD("dsc", "d", dsc);          // ÕÛ¿Û¶î
        MYSQL_ADD_FIELD("total", "d", total);      // ÉÌÆ·½ğ¶î
    }
=======
#ifndef _SELLINFODO_H_
#define _SELLINFODO_H_
#include "../DoInclude.h"

/**
 * ÏúÊÛµ¥ÏêÇéDO
 */
class SellInfoDO :public BaseDO
{
	// ÏúÊÛÃ÷Ï¸Î¨Ò»±êÊ¶
	MYSQL_SYNTHESIZE(string, id, Id);
	// ËùÊôÏúÊÛµ¥ID£¨¹ØÁªsell.id£©
	MYSQL_SYNTHESIZE(string, pid, Pid);
	// ¹ØÁªÏêÇéID£¨SOR£¬Èç¶©µ¥Ã÷Ï¸£©
	MYSQL_SYNTHESIZE(string, source, Source);
	// ÉÌÆ·ID
	MYSQL_SYNTHESIZE(string, goods, Goods);
	// ÉÌÆ·¸¨ÖúÊôĞÔ£¨ÑÕÉ«¡¢³ß´çµÈ£©
	MYSQL_SYNTHESIZE(string, attr, Attr);
	// ¼ÆÁ¿µ¥Î»ID
	MYSQL_SYNTHESIZE(string, unit, Unit);
	// ·¢»õ²Ö¿âID
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	// ÉÌÆ·Åú´ÎºÅ
	MYSQL_SYNTHESIZE(string, batch, Batch);
	// Éú²úÈÕÆÚ
	MYSQL_SYNTHESIZE(string, mfd, Mfd);
	// ÉÌÆ·µ¥¼Û£¨²»º¬Ë°£©
	MYSQL_SYNTHESIZE(double, price, Price);
	// ÏúÊÛÊıÁ¿£¨Ö§³ÖĞ¡Êı£©
	MYSQL_SYNTHESIZE(double, nums, Nums);
	// ÉÌÆ·ĞòÁĞºÅÁĞ±í£¨¶à¸öÓÃ¶ººÅ·Ö¸ô£©
	MYSQL_SYNTHESIZE(string, serial, Serial);
	// ÕÛ¿ÛÂÊ£¨°Ù·Ö±È£¬Èç90.00=9ÕÛ£©
	MYSQL_SYNTHESIZE(double, discount, Discount);
	// ÕÛ¿Û¶î£¨µ¥¼Û¡ÁÊıÁ¿¡ÁÕÛ¿ÛÂÊ£©
	MYSQL_SYNTHESIZE(double, dsc, Dsc);
	// ½ğ¶î£¨²»º¬Ë°£¬µ¥¼Û¡ÁÊıÁ¿-ÕÛ¿Û¶î£©
	MYSQL_SYNTHESIZE(double, total, Total);
	// Ë°ÂÊ£¨°Ù·Ö±È£¬Èç13.00=13%£©
	MYSQL_SYNTHESIZE(double, tax, Tax);
	// Ë°¶î£¨½ğ¶î¡ÁË°ÂÊ£©
	MYSQL_SYNTHESIZE(double, tat, Tat);
	// ¼ÛË°ºÏ¼Æ£¨½ğ¶î+Ë°¶î£©
	MYSQL_SYNTHESIZE(double, tpt, Tpt);
	// ±¸×¢ĞÅÏ¢
	MYSQL_SYNTHESIZE(string, data, Data);
	// ÍË»õÊıÁ¿
	MYSQL_SYNTHESIZE(double, retreat, Retreat);
public:
	SellInfoDO("sell_info") : BaseDO("sell_info")
	{
		// Ö÷¼ü×Ö¶Î£¨·Ç¿Õ+Ö÷¼ü£©
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// ½¨±íÊ± NOT NULL µÄ×Ö¶Î£¨__NULL_ABLE__=false£©
		MYSQL_ADD_FIELD_NULLABLE("pid", "s", pid, false);
		MYSQL_ADD_FIELD_NULLABLE("goods", "s", goods, false);
		MYSQL_ADD_FIELD_NULLABLE("unit", "s", unit, false);
		MYSQL_ADD_FIELD_NULLABLE("price", "d", price, false);
		MYSQL_ADD_FIELD_NULLABLE("nums", "d", nums, false);
		MYSQL_ADD_FIELD_NULLABLE("discount", "d", discount, false);
		MYSQL_ADD_FIELD_NULLABLE("dsc", "d", dsc, false);
		MYSQL_ADD_FIELD_NULLABLE("total", "d", total, false);
		MYSQL_ADD_FIELD_NULLABLE("tax", "d", tax, false);
		MYSQL_ADD_FIELD_NULLABLE("tat", "d", tat, false);
		MYSQL_ADD_FIELD_NULLABLE("tpt", "d", tpt, false);
		// ½¨±íÊ±ÔÊĞíÎªNULLµÄ×Ö¶Î£¨__NULL_ABLE__=true£©
		MYSQL_ADD_FIELD_NULLABLE("source", "s", source, true);
		MYSQL_ADD_FIELD_NULLABLE("attr", "s", attr, true);
		MYSQL_ADD_FIELD_NULLABLE("warehouse", "s", warehouse, true);
		MYSQL_ADD_FIELD_NULLABLE("batch", "s", batch, true);
		MYSQL_ADD_FIELD_NULLABLE("mfd", "dt", mfd, true);
		MYSQL_ADD_FIELD_NULLABLE("serial", "s", serial, true);
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true);
		MYSQL_ADD_FIELD_NULLABLE("retreat", "d", retreat, true);
	}
>>>>>>> remotes/origin/c6-v1.0-è€å‡¡å¤«ä¿—å­
};

// ¶¨ÒåÒ»¸öÖÇÄÜÖ¸Õë±ğÃû·½±ãÊ¹ÓÃ
typedef std::shared_ptr<SellInfoDO> PtrSellInfoDO;
<<<<<<< HEAD
#endif // SELL_INFO_DO_H
=======

#endif // !_SELLINFODO_H_
>>>>>>> remotes/origin/c6-v1.0-è€å‡¡å¤«ä¿—å­
