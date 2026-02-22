#pragma once

/*
@author: WEI伦
@date: 2025/10/26
*/

#ifndef _SALES_RANKING_TABLE_WRAPPER_H_
#define _SALES_RANKING_TABLE_WRAPPER_H_
#include "../../domain/do/sales_ranking_report/SalesRankingReportViewDO.h"
#include "Mapper.h"
class SalesRankingReportMapper :public Mapper<PtrSalesRankingReportViewDO>
{
public :
	PtrSalesRankingReportViewDO mapper(ResultSet* resultSet) const override {
		PtrSalesRankingReportViewDO res = std::make_shared<SalesRankingReportViewDO>();

		// 直接从数据库表映射的字段
		res->setName(resultSet->getString("name"));
		res->setNumber(resultSet->getString("number"));
		res->setSpec(resultSet->getString("spec"));
		res->setAttr(resultSet->getString("attr"));
		res->setUnit(resultSet->getString("unit"));
		res->setNums(resultSet->getDouble("nums"));
		res->setDsc(resultSet->getDouble("dsc"));
		res->setTat(resultSet->getDouble("tat"));
		res->setTpt(resultSet->getDouble("tpt"));

		// 需要计算的字段
		double nums = resultSet->getDouble("nums");
		double buyPrice = resultSet->getDouble("buy_price"); // 商品进价
		double totalPrice = resultSet->getDouble("tpt");     // 价税合计

		// 计算成本总额 = 数量 × 进价
		double bct = nums * buyPrice;
		res->setBct(bct);

		// 计算单位成本 = 进价
		res->setUct(buyPrice);

		// 计算商品利润 = 价税合计 - 成本总额
		double gpt = totalPrice - bct;
		res->setGpt(gpt);

		// 计算商品利润率 = (商品利润 / 价税合计) × 100%
		double gpr = 0.0;
		if (totalPrice > 0) {
			gpr = (gpt / totalPrice) * 100.0;
		}
		// 将利润率转换为字符串格式，保留2位小数
		char gprStr[32];
		sprintf(gprStr, "%.2f%%", gpr);
		res->setGpr(std::string(gprStr));

		return res;
	}
};
#endif 