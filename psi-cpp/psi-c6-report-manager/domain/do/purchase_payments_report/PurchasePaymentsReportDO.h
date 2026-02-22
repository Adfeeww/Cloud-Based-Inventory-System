#pragma once
#ifndef _PURCHASE_PAYMENTS_REPORT_DO_
#define _PURCHASE_PAYMENTS_REPORT_DO_
#include "../DoInclude.h"


/*
商品收发明细表视图类
*/
class PurchasePaymentsReportViewDO : public BaseDO
{
	//id
	MYSQL_SYNTHESIZE(string, id, Id);
	//单据类型
	MYSQL_SYNTHESIZE(string, bill_type, BillType);
	//所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	//往来单位
	MYSQL_SYNTHESIZE(string, associated_companies, AssociatedCompanies);
	//单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	//单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	//商品名称
	MYSQL_SYNTHESIZE(string, goods, Goods);
	//辅助属性
	MYSQL_SYNTHESIZE(string, attr, Attr);
	//仓库
	MYSQL_SYNTHESIZE(string, warehouse, Warehouse);
	//单位
	MYSQL_SYNTHESIZE(string, unit, Unit);
	////入库
	//MYSQL_SYNTHESIZE(string, stock_receipt, StockReceipt);
	////出库
	//MYSQL_SYNTHESIZE(string, stock_issue, StockIssue);
	////汇总
	//MYSQL_SYNTHESIZE(string, summary, Summary);
	// 入库 - 成本
	MYSQL_SYNTHESIZE(double, stock_receiptUct, StockReceiptUct);
	// 入库 - 数量
	MYSQL_SYNTHESIZE(int, stock_receiptUns, StockReceiptUns);
	// 入库 - 总成本
	MYSQL_SYNTHESIZE(double, stock_receiptBct, StockReceiptBct);
	// 出库 - 成本
	MYSQL_SYNTHESIZE(double, stock_issueUct, StockIssueUct);
	// 出库 - 数量
	MYSQL_SYNTHESIZE(int, stock_issueUns, StockIssueUns);
	// 出库 - 总成本
	MYSQL_SYNTHESIZE(double, stock_issueBct, StockIssueBct);
	// 汇总 - 成本
	MYSQL_SYNTHESIZE(double, summaryUct, SummaryUct);
	// 汇总 - 数量
	MYSQL_SYNTHESIZE(int, summaryUns, SummaryUns);
	// 汇总 - 总成本
	MYSQL_SYNTHESIZE(double, summaryBct, SummaryBct);

public:
	PurchasePaymentsReportViewDO() : BaseDO(std::string(""))  // 使用空表名，因为这是查询结果视图
	{
		//// 基本商品信息字段
		//MYSQL_ADD_FIELD("bill_type", "s", BillType);
		//MYSQL_ADD_FIELD("frame", "s", Frame);
		//MYSQL_ADD_FIELD("associated_companies", "s", AssociatedCompanies);
		//MYSQL_ADD_FIELD("time", "s", Time);
		//MYSQL_ADD_FIELD("number", "s", Number);
		//MYSQL_ADD_FIELD("goods", "s", Goods);
		//MYSQL_ADD_FIELD("attr", "s", Attr);
		//MYSQL_ADD_FIELD("warehouse", "s", Warehouse);
		//MYSQL_ADD_FIELD("unit", "s", Unit);
		//// 入库数据字段
		//MYSQL_ADD_FIELD("stock_receiptUct", "d", StockReceiptUct);
		//MYSQL_ADD_FIELD("stock_receiptUns", "ll", StockReceiptUns);
		//MYSQL_ADD_FIELD("stock_receiptBct", "d", StockReceiptBct);
		//// 出库数据字段
		//MYSQL_ADD_FIELD("stock_issueUct", "d", StockIssueUct);
		//MYSQL_ADD_FIELD("stock_issueUns", "ll", StockIssueUns);
		//MYSQL_ADD_FIELD("stock_issueBct", "d", StockIssueBct);
		//// 汇总数据字段
		//MYSQL_ADD_FIELD("summaryUct", "d", SummaryUct);
		//MYSQL_ADD_FIELD("summaryUns", "ll", SummaryUns);
		//MYSQL_ADD_FIELD("summaryBct", "d", SummaryBct);
	}
};

typedef std::shared_ptr<PurchasePaymentsReportViewDO> PtrPprViewDO;


#endif