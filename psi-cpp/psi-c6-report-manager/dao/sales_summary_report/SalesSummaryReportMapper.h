#pragma once


#ifndef _SalesSummaryReport_H_
#define _SalesSummaryReport_H_
#include "../../domain/do/sales_summary_report/SalesSummaryReportDO.h"
#include "Mapper.h"

class SalesSummaryReportMapper : public Mapper<SalesSummaryReportViewDO>{
public:
    SalesSummaryReportViewDO mapper(ResultSet* resultSet) const override {
        SalesSummaryReportViewDO res;

        // 映射基础字段
        res.setGoods(resultSet->getString("goods"));
        res.setAttr(resultSet->getString("attr"));
        res.setWarehouse(resultSet->getString("warehouse"));
        res.setUnit(resultSet->getString("unit"));

        // 销售相关字段
        res.setSalePrice(resultSet->getDouble("sell_price"));
        res.setSaleNums(resultSet->getDouble("sell_nums"));
        res.setSaleTotal(resultSet->getDouble("sell_total"));

        // 退货相关字段
        res.setSrePrice(resultSet->getDouble("return_price"));
        res.setSreNums(resultSet->getDouble("return_nums"));
        res.setSreTotal(resultSet->getDouble("return_total"));

        // 计算字段
        res.setTotalNums(resultSet->getDouble("total_nums"));
        res.setTotalAmount(resultSet->getDouble("total_amount"));

        return res;
    }
};

#endif // !_SalesSummaryReport_H_