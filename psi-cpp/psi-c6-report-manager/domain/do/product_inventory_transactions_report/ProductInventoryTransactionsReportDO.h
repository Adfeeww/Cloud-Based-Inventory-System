#pragma once
#ifndef _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DO_
#define _PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DO_
#include "../DoInclude.h"


/*
采购付款表视图类
*/
class ProductInventoryTransactionsReportViewDO : public BaseDO
{
	//编号
	MYSQL_SYNTHESIZE(string, id, Id);
	//单据类型
	MYSQL_SYNTHESIZE(string, bill_type, BillType);
	//所属组织
	MYSQL_SYNTHESIZE(string, frame, Frame);
	//供应商
	MYSQL_SYNTHESIZE(string, seller, Seller);
	//单据时间
	MYSQL_SYNTHESIZE(string, time, Time);
	//单据编号
	MYSQL_SYNTHESIZE(string, number, Number);
	//单据金额
	MYSQL_SYNTHESIZE(double, amount_documents, Amount_documents);
	//实际金额
	MYSQL_SYNTHESIZE(double, actual_amount, Actual_amount);
	//单据付款
	MYSQL_SYNTHESIZE(double, bill_document, Bill_document);
	//应付款余额
	MYSQL_SYNTHESIZE(double, amount_payable, Amount_payable);
	//付款率
	MYSQL_SYNTHESIZE(double, rate_payment, Rate_payment);
	//核销状态
	MYSQL_SYNTHESIZE(string, verification_status, Verification_status);
	//备注信息
	MYSQL_SYNTHESIZE(string, data, Data);
public:
	ProductInventoryTransactionsReportViewDO() : BaseDO(std::string("")) {}  // 使用空表名，因为这是查询结果视图
};

typedef std::shared_ptr<ProductInventoryTransactionsReportViewDO> PtrPitrViewDO;

#endif // !_PRODUCT_INVENTORY_TRANSACTIONS_REPORT_DO_