#pragma once

#ifndef PROCUREMENT_DETAIL_REPORT_DO_H
#define PROCUREMENT_DETAIL_REPORT_DO_H

#include "../DoInclude.h"

/**
 *  采购明细表视图类
 */

class ProcurementDetailReportViewDO : public BaseDO
{
	//编号
	MYSQL_SYNTHESIZE(string, id, Id);
	//单据类型
	MYSQL_SYNTHESIZE(string, source, Source);
	//所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	//供应商
	MYSQL_SYNTHESIZE(string, supplier, Supplier);
	//单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	//单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	//商品名称
	MYSQL_SYNTHESIZE(string, goods, Goods);
	//辅助属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	//单位
	MYSQL_SYNTHESIZE(string, unit, Unit);
	//仓库
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	// 单价
	MYSQL_SYNTHESIZE(double, price, Price);
	//数量
	MYSQL_SYNTHESIZE(double, nums, Nums);
	//折扣额
	MYSQL_SYNTHESIZE(double, dsc, Dsc);
	//金额
	MYSQL_SYNTHESIZE(double, total, Total);
	//税额
	MYSQL_SYNTHESIZE(double, tat, Tat);
	//价税合计
	MYSQL_SYNTHESIZE(double, tpt, Tpt);
	//备注信息
	MYSQL_SYNTHESIZE(string, datas, Data);
public:
	//构造函数
	ProcurementDetailReportViewDO() : BaseDO(std::string("")) {}
};






// 定义一个智能指针别名方便使用
typedef std::shared_ptr<ProcurementDetailReportViewDO> ProcurementDetailReportViewDOPtr;

#endif // PROCUREMENT_DETAIL_REPORT_DO_H