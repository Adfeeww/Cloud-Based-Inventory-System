#pragma once
#ifndef PROCUREMENT_RANKING_REPORT_DO_H
#define PROCUREMENT_RANKING_REPORT_DO_H

#include "../DoInclude.h"

/**
 * 商品信息DO
 * 用于存储商品基本信息
 */
class GoodsDataDO : public BaseDO
{
	// 商品ID
	MYSQL_SYNTHESIZE(string, id, Id);
	// 商品名称
	MYSQL_SYNTHESIZE(string, name, Name);
	// 商品编号
	MYSQL_SYNTHESIZE(string, number, Number);
	// 商品规格
	MYSQL_SYNTHESIZE(string, spec, Spec);
	// 商品单位
	MYSQL_SYNTHESIZE(string, unit, Unit);

public:
	GoodsDataDO() : BaseDO("goods")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD("number", "s", number);
		MYSQL_ADD_FIELD("spec", "s", spec);
		MYSQL_ADD_FIELD("unit", "s", unit);
	}
};

/**
 * 排行数据DO
 * 用于存储排行相关数据
 */
class RankingDataDO : public BaseDO
{

	// 商品ID
	MYSQL_SYNTHESIZE(string, goods, Goods);
	// 属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	// 数量
	MYSQL_SYNTHESIZE(int, nums, Nums);


public:
	RankingDataDO() : BaseDO("buy_info|bre_info")
	{
		MYSQL_ADD_FIELD("goods", "s", goods);
		MYSQL_ADD_FIELD("attr", "s", attr);
		MYSQL_ADD_FIELD("nums", "i", nums);
	}
};

/**
 * 详细数据DO
 * 用于存储详细交易信息
 */
class DetailDataDO : public BaseDO
{
	// 类型
	MYSQL_SYNTHESIZE(string, type, Type);
	// 商品ID
	MYSQL_SYNTHESIZE(string, goods, Goods);
	// 属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	// ID
	MYSQL_SYNTHESIZE(string, id, Id);
	// 折扣额
	MYSQL_SYNTHESIZE(double, dsc, Dsc);
	// 总金额
	MYSQL_SYNTHESIZE(double, tat, Tat);
	// 总价格
	MYSQL_SYNTHESIZE(double, tpt, Tpt);


public:
	DetailDataDO() : BaseDO("buy_info|bre_info")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("type", "s", type);
		MYSQL_ADD_FIELD("goods", "s", goods);
		MYSQL_ADD_FIELD("attr", "s", attr);
		MYSQL_ADD_FIELD("dsc", "s", dsc);
		MYSQL_ADD_FIELD("tat", "d", tat);
		MYSQL_ADD_FIELD("tpt", "d", tpt);
	}
};

/**
 * 成本数据DO
 * 用于存储成本相关信息
 */
class CostDataDO : public BaseDO
{
	// 类型
	MYSQL_SYNTHESIZE(string, type, Type);
	// 信息ID (对应buy_info或者bre_info的id)
	MYSQL_SYNTHESIZE(string, info, Info);
	// 商品ID
	MYSQL_SYNTHESIZE(string, goods, Goods);
	// 商品属性
	MYSQL_SYNTHESIZE(string,attr,Attr);
	// 数量
	MYSQL_SYNTHESIZE(int, nums, Nums);
	// 基础成本
	MYSQL_SYNTHESIZE(double, bct, Bct);


public:
	CostDataDO() : BaseDO("cost_data")
	{
		MYSQL_ADD_FIELD("type", "s", type);
		MYSQL_ADD_FIELD("info", "s", info);
		MYSQL_ADD_FIELD("goods", "s", goods);
		MYSQL_ADD_FIELD("nums", "i", nums);
		MYSQL_ADD_FIELD("bct", "d", bct);
	}
private:
	// 主键ID
	string id;
};

/**
 * 采购排行视图DO
 * 组合多个DO的数据结构，用于最终返回给前端的数据
 */
class ProcurementRankingViewDO : public BaseDO
{
	MYSQL_SYNTHESIZE(string, name, Name);    // 商品名称
	MYSQL_SYNTHESIZE(string, number, Number); // 商品编号
	MYSQL_SYNTHESIZE(string, spec, Spec);    // 规格型号
	MYSQL_SYNTHESIZE(string, attr, Attr);    // 辅助属性（如颜色、尺寸等）
	MYSQL_SYNTHESIZE(string, unit, Unit);    // 计量单位
	MYSQL_SYNTHESIZE(double, nums, Nums);    // 采购总数量（汇总）
	MYSQL_SYNTHESIZE(double, dsc, Dsc);      // 总折扣额（汇总）
	MYSQL_SYNTHESIZE(double, tat, Tat);      // 总税额（汇总）
	MYSQL_SYNTHESIZE(double, tpt, Tpt);      // 价税合计（汇总，含税总金额）
	MYSQL_SYNTHESIZE(double, bct, Bct);      // 总成本（汇总，采购成本总和）
	MYSQL_SYNTHESIZE(double, uct, Uct);      // 单位成本（平均成本，通过计算得出）


public:
	ProcurementRankingViewDO() : BaseDO("procurement_ranking_view")
	{
	}
};

// 为各个DO类定义智能指针类型
typedef std::shared_ptr<GoodsDataDO> PtrGoodsDataDO;
typedef std::shared_ptr<RankingDataDO> PtrRankingDataDO;
typedef std::shared_ptr<DetailDataDO> PtrDetailDataDO;
typedef std::shared_ptr<CostDataDO> PtrCostDataDO;
typedef std::shared_ptr<ProcurementRankingViewDO> PtrProcurementRankingViewDO;

#endif // PROCUREMENT_RANKING_REPORT_DO_H