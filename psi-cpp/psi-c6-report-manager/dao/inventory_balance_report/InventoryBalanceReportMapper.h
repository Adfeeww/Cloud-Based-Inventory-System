#pragma once

#ifndef _INVENTORY_BALANCE_REPORT_WRAPPER_H_
#define _INVENTORY_BALANCE_REPORT_WRAPPER_H_

#include "Mapper.h"

#include "../../domain/do/inventory_balance_report/InventoryBalanceReportDO.h"

/*
库存余额报表字段匹配映射-创建智能指针对象
每个记录代表一个商品在一个仓库的库存信息
*/
class InventoryBalanceReportWrapperPtr : public Mapper<InventoryBalanceReportViewDOPtr>
{
public:
	InventoryBalanceReportViewDOPtr mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<InventoryBalanceReportViewDO>();
		
		// 基本信息
		data->setName(resultSet->getString("name"));
		data->setNumber(resultSet->getString("number"));
		
		data->setUnit(resultSet->getString("unit"));
		data->setWarehouseName(resultSet->getString("warehouse_name"));
		data->setCost(resultSet->getDouble("cost"));
		data->setQty(resultSet->getDouble("qty"));
		data->setTotalCost(resultSet->getDouble("total_cost"));
		
		return data;
	}
};

#endif //_INVENTORY_BALANCE_REPORT_WRAPPER_H_