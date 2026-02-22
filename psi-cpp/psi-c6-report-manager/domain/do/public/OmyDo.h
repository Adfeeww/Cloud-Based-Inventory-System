#pragma once
#ifndef _OMY_DO_
#define _OMY_DO_
#include "../DoInclude.h"

/**
 * 付款单数据对象
 */
class OmyDO : public BaseDO
{
	// ID
	MYSQL_SYNTHESIZE(string, id, Id);
	// 所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	// 供应商
	MYSQL_SYNTHESIZE(string, supplier, Supplier);
	// 单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	// 单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	// 单据成本
	MYSQL_SYNTHESIZE(double, total, Total);
	// 关联人员
	MYSQL_SYNTHESIZE(string, people, People);
	// 单据附件
	MYSQL_SYNTHESIZE(string, file, File);
	// 备注信息
	MYSQL_SYNTHESIZE(string, data, Data);
	// 扩展信息
	MYSQL_SYNTHESIZE(string, more, More);
	// 审核状态
	MYSQL_SYNTHESIZE(int, examine, Examine);
	// 核销状态
	MYSQL_SYNTHESIZE(int, nucleus, Nucleus);
	// 制单人
	MYSQL_SYNTHESIZE(string, user, User);
public:
	OmyDO() : BaseDO("omy")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("frame", "s", frame);
		MYSQL_ADD_FIELD("supplier", "s", supplier);
		MYSQL_ADD_FIELD("time", "s", time);
		MYSQL_ADD_FIELD("number", "s", number);
		MYSQL_ADD_FIELD("total", "d", total);
		MYSQL_ADD_FIELD("people", "s", people);
		MYSQL_ADD_FIELD("file", "s", file);
		MYSQL_ADD_FIELD("data", "s", data);
		MYSQL_ADD_FIELD("more", "s", more);
		MYSQL_ADD_FIELD("examine", "i", examine);
		MYSQL_ADD_FIELD("nucleus", "i", nucleus);
		MYSQL_ADD_FIELD("user", "s", user);
	}
};

// 为OmyDO对象指针设定一个别名
typedef std::shared_ptr<OmyDO> PtrOmyDO;
#endif // !_OMY_DO_#pragma once
