#pragma once

#ifndef _PROCUREMENT_DETAIL_REPORT_WRAPPER_H_
#define _PROCUREMENT_DETAIL_REPORT_WRAPPER_H_

#include "Mapper.h"

#include "../../domain/do/procurement_detail_report/ProcurementDetailReportDO.h"


/*
采购明细表字段匹配映射-创建智能指针对象
*/
class ProcurementDetailReportWrapperPtr : public Mapper<ProcurementDetailReportViewDOPtr>
{
public:
	ProcurementDetailReportViewDOPtr mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<ProcurementDetailReportViewDO>();
		data->setId(resultSet->getString("id"));
		data->setSource(resultSet->getString("source"));
		data->setFrame(resultSet->getString("frame"));
		data->setSupplier(resultSet->getString("supplier"));
		data->setTime(resultSet->getString("time"));
		data->setNumber(resultSet->getString("number"));
		data->setGoods(resultSet->getString("goods"));
		data->setAttr(resultSet->getString("attr"));
		data->setUnit(resultSet->getString("unit"));
		data->setWarehouse(resultSet->getString("warehouse"));
		data->setPrice(resultSet->getDouble("price"));
		data->setNums(resultSet->getDouble("nums"));
		data->setDsc(resultSet->getDouble("dsc"));
		data->setTotal(resultSet->getDouble("total"));
		data->setTat(resultSet->getDouble("tat"));
		data->setTpt(resultSet->getDouble("tpt"));
		data->setData(resultSet->getString("data"));
        return data;
    }
};

#endif //_PROCUREMENT_DETAIL_REPORT_WRAPPER_H_