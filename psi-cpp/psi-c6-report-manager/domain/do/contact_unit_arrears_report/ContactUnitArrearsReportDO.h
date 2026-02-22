#pragma once
#ifndef  _CONTACT_UNIT_ARREARS_REPORT_DO_
#define _CONTACT_UNIT_ARREARS_REPORT_DO_
#include "../DoInclude.h"

/**
 * 往来单位欠款表数据模型
 */
class ContactUnitArrearsReportViewDO :public BaseDO
{
	// 往来单位欠款唯一标识
	MYSQL_SYNTHESIZE(string, id, Id);
	//1单位类型
	MYSQL_SYNTHESIZE(string, contactType, ContactType);
	//2单位名称
	MYSQL_SYNTHESIZE(string, name, Name);
	//3单位编号
	MYSQL_SYNTHESIZE(string, number, Number);
	//4应收款余额
	MYSQL_SYNTHESIZE(double, receivableBal, ReceivableBal);
	//5应付款余额
	MYSQL_SYNTHESIZE(double, payableBal, PayableBal);
	//6备注信息
	MYSQL_SYNTHESIZE(string, data, Data);

public:
	ContactUnitArrearsReportViewDO() : BaseDO("customer")
	{
		// 主键字段（非空+主键）
		MYSQL_ADD_FIELD_PK("id", "s", id);
		// 建表时 NOT NULL 的字段（__NULL_ABLE__=false）
		MYSQL_ADD_FIELD_NULLABLE("contactType", "s", contactType, false);
		MYSQL_ADD_FIELD_NULLABLE("name", "s", name, false);
		MYSQL_ADD_FIELD_NULLABLE("number", "s", number, false);

		// 建表时允许为NULL的字段（__NULL_ABLE__=true）
		MYSQL_ADD_FIELD_NULLABLE("receivableBal", "d", receivableBal, true);
		MYSQL_ADD_FIELD_NULLABLE("payableBal", "d", payableBal, true);
		MYSQL_ADD_FIELD_NULLABLE("data", "s", data, true);
	}
};

// 定义一个智能指针别名方便使用
typedef std::shared_ptr<ContactUnitArrearsReportViewDO> PtrContactUnitArrearsReportViewDO;

#endif // _CONTACT_UNIT_ARREARS_REPORT_DO_