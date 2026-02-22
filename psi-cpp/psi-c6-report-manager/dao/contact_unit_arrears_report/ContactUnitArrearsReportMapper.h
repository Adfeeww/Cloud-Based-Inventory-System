#pragma once

#ifndef _CONTACT_UNIT_ARREARS_REPORT_MAPPER_
#define _CONTACT_UNIT_ARREARS_REPORT_MAPPER_

#include "Mapper.h"
#include "../../domain/do/contact_unit_arrears_report/ContactUnitArrearsReportDO.h"

/**
 * 往来单位欠款表字段匹配映射（与DO字段顺序、SQL查询字段顺序严格对齐）
 */
class ContactUnitArrearsReportMapper : public Mapper<ContactUnitArrearsReportViewDO>
{
public:
	ContactUnitArrearsReportViewDO mapper(ResultSet* resultSet) const override
	{
		ContactUnitArrearsReportViewDO data;
		data.setId(resultSet->getString(1));
		if (resultSet->getInt(2) == 0) data.setContactType("customer");//客户 ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType0")
		else data.setContactType("supplier");//供应商 ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType1")
		data.setName(resultSet->getString(3));
		data.setNumber(resultSet->getString(4));
		data.setReceivableBal(resultSet->getDouble(5));
		data.setPayableBal(resultSet->getDouble(6));
		data.setData(resultSet->getString(7));
		
		return data;
	}
};

/**
 * 往来单位欠款表字段匹配映射-创建智能指针对象
 */
class PtrContactUnitArrearsReportMapper : public Mapper<PtrContactUnitArrearsReportViewDO>
{
public:
	PtrContactUnitArrearsReportViewDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<ContactUnitArrearsReportViewDO>();
		data->setId(resultSet->getString(1));
		if (resultSet->getInt(2) == 0) data->setContactType("customer");//客户 ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType0")
		else data->setContactType("supplier");//供应商 ZH_WORDS_GETTER("contact_unit_arrears_report.cs.contactType1")
		data->setName(resultSet->getString(3));
		data->setNumber(resultSet->getString(4));
		data->setReceivableBal(resultSet->getDouble(5));
		data->setPayableBal(resultSet->getDouble(6));
		data->setData(resultSet->getString(7));
		
		return data;
	}
};

#endif // _CONTACT_UNIT_ARREARS_REPORT_MAPPER_