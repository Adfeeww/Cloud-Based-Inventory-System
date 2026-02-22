#pragma once
#ifndef GOODS_DO_H
#define GOODS_DO_H

#ifndef _GOODS_DO_
#define _GOODS_DO_
#include "../DoInclude.h"

/**
 * …Ã∆∑±Ì µÃÂ¿‡
 */
class GoodsDO : public BaseDO
{
    // ±‡∫≈
    MYSQL_SYNTHESIZE(string, id, Id);
    // …Ã∆∑√˚≥∆
    MYSQL_SYNTHESIZE(string, name, Name);
    // ∆¥“Ù–≈œ¢
    MYSQL_SYNTHESIZE(string, py, Py);
    // …Ã∆∑±‡∫≈
    MYSQL_SYNTHESIZE(string, number, Number);
    // πÊ∏Ò–Õ∫≈
    MYSQL_SYNTHESIZE(string, spec, Spec);
    // …Ã∆∑¿‡±
    MYSQL_SYNTHESIZE(string, category, Category);
    // …Ã∆∑∆∑≈∆
    MYSQL_SYNTHESIZE(string, brand, Brand);
    // …Ã∆∑µ•Œª[*:≥£πÊµ•Œª|-1:∂‡µ•Œª]
    MYSQL_SYNTHESIZE(string, unit, Unit);
    // ≤…π∫º€∏Ò
    MYSQL_SYNTHESIZE(double, buy, Buy);
    // œ˙ €º€∏Ò
    MYSQL_SYNTHESIZE(double, sell, Sell);
    // …Ã∆∑Ãı¬Î
    MYSQL_SYNTHESIZE(string, code, Code);
    // …Ã∆∑ªıŒª
    MYSQL_SYNTHESIZE(string, location, Location);
    // ø‚¥Ê„–÷µ
    MYSQL_SYNTHESIZE(double, stock, Stock);
    // ≤˙∆∑¿‡–Õ[0:≥£πÊ…Ã∆∑|1:∑˛ŒÒ…Ã∆∑]
    MYSQL_SYNTHESIZE(int, type, Type);
    // ±∏◊¢–≈œ¢
    MYSQL_SYNTHESIZE(string, data, Data);
    // …Ã∆∑ÕºœÒ
    MYSQL_SYNTHESIZE(string, imgs, Imgs);
    // ÕºŒƒœÍ«È
    MYSQL_SYNTHESIZE(string, details, Details);
    // ∂‡µ•Œª≈‰÷√
    MYSQL_SYNTHESIZE(string, units, Units);
    // ’€ø€≤ﬂ¬‘
    MYSQL_SYNTHESIZE(string, strategy, Strategy);
    // –Ú¡–≤˙∆∑[0:πÿ±’|1:∆Ù”√]
    MYSQL_SYNTHESIZE(int, serial, Serial);
    // ≈˙¥Œ≤˙∆∑[0:πÿ±’|1:∆Ù”√]
    MYSQL_SYNTHESIZE(int, batch, Batch);
    // ”––ß∆⁄[0:πÿ±’|1:∆Ù”√]
    MYSQL_SYNTHESIZE(int, validity, Validity);
    // ±£÷ ∆⁄
    MYSQL_SYNTHESIZE(int, protect, Protect);
    // ‘§æØ∑ß÷µ
    MYSQL_SYNTHESIZE(int, threshold, Threshold);
    // ¿©’π–≈œ¢
    MYSQL_SYNTHESIZE(string, more, More);
public:
    GoodsDO() : BaseDO("goods")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
        MYSQL_ADD_FIELD("name", "s", name);
        MYSQL_ADD_FIELD("py", "s", py);
        MYSQL_ADD_FIELD("number", "s", number);
        MYSQL_ADD_FIELD("spec", "s", spec);
        MYSQL_ADD_FIELD("category", "s", category);
        MYSQL_ADD_FIELD("brand", "s", brand);
        MYSQL_ADD_FIELD("unit", "s", unit);
        MYSQL_ADD_FIELD("buy", "d", buy);
        MYSQL_ADD_FIELD("sell", "d", sell);
        MYSQL_ADD_FIELD("code", "s", code);
        MYSQL_ADD_FIELD("location", "s", location);
        MYSQL_ADD_FIELD("stock", "d", stock);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("data", "s", data);
        MYSQL_ADD_FIELD("imgs", "s", imgs);
        MYSQL_ADD_FIELD("details", "s", details);
        MYSQL_ADD_FIELD("units", "s", units);
        MYSQL_ADD_FIELD("strategy", "s", strategy);
        MYSQL_ADD_FIELD("serial", "i", serial);
        MYSQL_ADD_FIELD("batch", "i", batch);
        MYSQL_ADD_FIELD("validity", "i", validity);
        MYSQL_ADD_FIELD("protect", "i", protect);
        MYSQL_ADD_FIELD("threshold", "i", threshold);
        MYSQL_ADD_FIELD("more", "s", more);
    }
};
<<<<<<< HEAD
typedef std::shared_ptr<GoodsDO> PtrGoodsDO;
#endif // GOODS_DO_H
=======

typedef std::shared_ptr<GoodsDO> PtrGoodsDO;
#endif // !_GOODS_DO_
>>>>>>> remotes/origin/c6-v1.0-ËÄÅÂá°Â§´‰øóÂ≠ê
