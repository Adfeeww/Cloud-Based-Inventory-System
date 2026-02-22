#pragma once
#ifndef _PROCUREMENT_SUMMARY_LIST_MAPPER_
#define _PROCUREMENT_SUMMARY_LIST_MAPPER_

#include "Mapper.h"
#include "../../domain/do/procurement_summary_list/ProcurementSummaryListDO.h"
#include <string>

/**
 * 采购汇总列表映射器（普通对象版）
 */
class ProcurementSummaryListMapper : public Mapper<ProcurementSummaryListViewDO>
{
public:
    ProcurementSummaryListViewDO mapper(ResultSet* resultSet) const override
    {
        ProcurementSummaryListViewDO data;

        data.setGoods(resultSet->getString("goods"));
        data.setAttr(resultSet->getString("attr"));
        data.setWarehouse(resultSet->getString("warehouse"));
        data.setUnit(resultSet->getString("unit"));

        data.setBuyPrice(resultSet->getDouble("buy_price"));
        data.setBuyNums(resultSet->getDouble("buy_nums"));
        data.setBuyAmount(resultSet->getDouble("buy_amount"));

        data.setBrePrice(resultSet->getDouble("bre_price"));
        data.setBreNums(resultSet->getDouble("bre_nums"));
        data.setBreAmount(resultSet->getDouble("bre_amount"));

        data.setTotalNums(resultSet->getDouble("total_nums"));
        data.setTotalAmount(resultSet->getDouble("total_amount"));

        data.setSupplier(resultSet->getString("supplier")); 
        data.setUser(resultSet->getString("user"));
        data.setPeople(resultSet->getString("people"));

        data.setBuyTotalAmount(resultSet->getDouble("buy_total_amount"));
        data.setBreTotalAmount(resultSet->getDouble("bre_total_amount"));
        data.setSummaryAmount(resultSet->getDouble("summary_amount"));

        return data;
    }
};

/**
 * 采购汇总列表映射器（智能指针版）
 */
class PtrProcurementSummaryListMapper : public Mapper<PtrProcurementSummaryListViewDO>
{
public:
    PtrProcurementSummaryListViewDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<ProcurementSummaryListViewDO>();

        data->setGoods(resultSet->getString("goods"));
        data->setAttr(resultSet->getString("attr"));
        data->setWarehouse(resultSet->getString("warehouse"));
        data->setUnit(resultSet->getString("unit"));

        data->setBuyPrice(resultSet->getDouble("buy_price"));
        data->setBuyNums(resultSet->getDouble("buy_nums"));
        data->setBuyAmount(resultSet->getDouble("buy_amount"));

        data->setBrePrice(resultSet->getDouble("bre_price"));
        data->setBreNums(resultSet->getDouble("bre_nums"));
        data->setBreAmount(resultSet->getDouble("bre_amount"));

        data->setTotalNums(resultSet->getDouble("total_nums"));
        data->setTotalAmount(resultSet->getDouble("total_amount"));

        data->setSupplier(resultSet->getString("supplier")); 
        data->setUser(resultSet->getString("user"));
        data->setPeople(resultSet->getString("people"));

        data->setBuyTotalAmount(resultSet->getDouble("buy_total_amount"));
        data->setBreTotalAmount(resultSet->getDouble("bre_total_amount"));
        data->setSummaryAmount(resultSet->getDouble("summary_amount"));

        return data;
    }
};

#endif // !_PROCUREMENT_SUMMARY_LIST_MAPPER_