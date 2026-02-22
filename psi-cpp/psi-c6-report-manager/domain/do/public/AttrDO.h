#pragma once
#ifndef ATTRDO_H
#define ATTRDO_H
#include "../DoInclude.h"

class AttrDO : public BaseDO
{
	//文件唯一标识符
	MYSQL_SYNTHESIZE(std::string, id, Id);
	//所属商品
	MYSQL_SYNTHESIZE(std::string, pid, Pid);
	//属性名称
	MYSQL_SYNTHESIZE(std::string, name, Name);	
	//采购价格
	MYSQL_SYNTHESIZE(double, buy, Buy);
	//销售价格
	MYSQL_SYNTHESIZE(double, sell, Sell);
	//条形码
	MYSQL_SYNTHESIZE(std::string, code, Code);
public:
	AttrDO() : BaseDO("attr")
	{
		MYSQL_ADD_FIELD_PK("id", "s", id);
		MYSQL_ADD_FIELD("pid", "s", pid);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD("buy", "d", buy);
		MYSQL_ADD_FIELD("sell", "d", sell);
		MYSQL_ADD_FIELD_NULLABLE("code", "s", code, false);
	}
};

//"
// 定义一个智能指针别名方便使用
typedef std::shared_ptr<AttrDO> AttrPtr;

#endif // ATTRDO_H