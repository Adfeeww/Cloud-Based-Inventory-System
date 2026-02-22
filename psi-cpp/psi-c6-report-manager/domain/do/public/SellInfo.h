#pragma once
#ifndef SELL_INFO_DO_H
#define SELL_INFO_DO_H

#include "../DoInclude.h"

class SellInfoDO : public BaseDO
{
    // 主键ID
    MYSQL_SYNTHESIZE(string, id, Id);
    // 关联销售单ID
    MYSQL_SYNTHESIZE(string, sellId, SellId);
    // 商品ID
    MYSQL_SYNTHESIZE(string, goodsId, GoodsId);
    // 销售单价
    MYSQL_SYNTHESIZE(double, price, Price);
    // 销售数量
    MYSQL_SYNTHESIZE(int, nums, Nums);
    // 单位成本
    MYSQL_SYNTHESIZE(double, cost, Cost);
    // 折扣额
    MYSQL_SYNTHESIZE(double, dsc, Dsc);
    // 商品金额
    MYSQL_SYNTHESIZE(double, total, Total);

public:
    SellInfoDO() : BaseDO("sell_info")
    {
        MYSQL_ADD_FIELD_PK("id", "s", id);
        MYSQL_ADD_FIELD("sell_id", "s", sellId);   // 关联销售单
        MYSQL_ADD_FIELD("goods_id", "s", goodsId); // 关联商品
        MYSQL_ADD_FIELD("price", "d", price);      // 销售单价
        MYSQL_ADD_FIELD("nums", "i", nums);        // 销售数量
        MYSQL_ADD_FIELD("cost", "d", cost);        // 单位成本
        MYSQL_ADD_FIELD("dsc", "d", dsc);          // 折扣额
        MYSQL_ADD_FIELD("total", "d", total);      // 商品金额
    }
};

#endif // SELL_INFO_DO_H