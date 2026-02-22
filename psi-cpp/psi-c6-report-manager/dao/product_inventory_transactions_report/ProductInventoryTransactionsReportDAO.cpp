#include "ProductInventoryTransactionsReportDAO.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include "ProductInventoryTransactionsReportMapper.h"


// count：统计符合条件的商品数量（用于分页总数）
uint64_t ProductInventoryTransactionsReportDAO::count(const ProductInventoryTransactionsReportQuery::Wrapper& query)
{
	SqlParams params;

	string sql = R"(
		SELECT 
			COUNT(DISTINCT bill.id) 
		FROM 
			bill
		LEFT JOIN bill_info ON bill_info.pid = bill.id
	)";

	// 构建查询条件
	sql += queryConditionBuilder(query, params);

	std::cout << "[DEBUG] count SQL:\n" << sql << std::endl;
	std::cout << "[DEBUG] SqlParams (safe dump): total = " << params.size() << std::endl;

	uint64_t result = 0;
	try {
		result = sqlSession->executeQueryNumerical(sql, params);
	}
	catch (const std::exception& ex) {
		std::cerr << "[ERROR] executeQueryNumerical threw: " << ex.what() << std::endl;
	}
	catch (...) {
		std::cerr << "[ERROR] executeQueryNumerical threw unknown exception" << std::endl;
	}
	return result;
}


std::string ProductInventoryTransactionsReportDAO::queryConditionBuilder(const ProductInventoryTransactionsReportQuery::Wrapper& query, SqlParams& params)
{

	stringstream where;
	where << " WHERE 1=1";  // 软删除过滤
	
	// 1. 单据日期范围（最重要的条件）
	if (query->start_date) {
		std::string startDateTime = query->start_date.getValue("");
		where << " AND time >= ?";
		SQLPARAMS_PUSH(params, "s", std::string, startDateTime);
	}
	if (query->end_date) {
		std::string endDateTime = query->end_date.getValue("") + " 23:59:59";
		where << " AND time <= ?";
		SQLPARAMS_PUSH(params, "s", std::string, endDateTime);
	}

	// 2. 供应商查询（模糊匹配）
	if (query->seller) {
		std::string seller = query->seller.getValue("");
		if (!seller.empty()) {
			where << " AND seller LIKE ?";
			std::string sellerParam = "%" + query->seller.getValue("") + "%";
			SQLPARAMS_PUSH(params, "s", std::string, sellerParam);
		}
	}

	// 3. 单据编号查询（模糊匹配）
	if (query->number) {
		std::string number = query->number.getValue("");
		if (!number.empty()) {
			where << " AND number LIKE ?";
			std::string numberParam = "%" + query->number.getValue("") + "%";
			SQLPARAMS_PUSH(params, "s", std::string, numberParam);
		}
	}

	// 4. 核销状态查询（精确匹配）
	if (query->verification_status) {
		std::string verification_status = query->verification_status.getValue("");
		if (!verification_status.empty()) {
			where << " AND verification_status = ?";
			SQLPARAMS_PUSH(params, "s", std::string, query->verification_status.getValue(""));
		}
	}

	// 5. 单据类型查询（精确匹配）
	if (query->bill_type) {
		std::string bill_type = query->bill_type.getValue("");
		if (!bill_type.empty()) {
			where << " AND bill_type = ?";
			SQLPARAMS_PUSH(params, "s", std::string, query->bill_type.getValue(""));
		}
	}

	return where.str();
}

/**
 * 采购付款表
 * 使用的数据库表：buy（采购单），bre（采购退货单），bill（核销单），bill_info（核销单详情）
 * 查询条件:
 */
std::list<PtrPitrViewDO> ProductInventoryTransactionsReportDAO::selectWithPage(const ProductInventoryTransactionsReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
{
	if (!query)
	{
		return {};  // Query为空，返回空列表
	}

	std::string sql = R"(
SELECT *
FROM(
		SELECT
			bi.mold AS bill_type,
			b.frame AS frame,
			b.supplier AS seller,
			DATE(b.time) AS time,
			b.number AS number,
		CASE 
			WHEN bi.mold = '采购单' AND b.number = i.number THEN i.total
			WHEN bi.mold = '采购退货单' AND b.number = o.number THEN o.total
		END AS amount_documents,
		
		CASE 
			WHEN bi.mold = '采购单' AND b.number = i.number THEN i.actual
			WHEN bi.mold = '采购退货单' AND b.number = o.number THEN o.actual
		END AS actual_amount,
		
		CASE 
			WHEN bi.mold = '采购单' AND b.number = i.number THEN i.money
			WHEN bi.mold = '采购退货单' AND b.number = o.number THEN o.money
		END AS bill_document,
		
		CASE 
			WHEN bi.mold = '采购单' AND b.number = i.number THEN i.actual - i.money
			WHEN bi.mold = '采购退货单' AND b.number = o.number THEN o.actual - o.money
		END AS amount_payable,
		
		CASE
			WHEN bi.mold = '采购单' AND b.number = i.number THEN 
			CASE  
				WHEN i.money IS NULL OR i.money = 0 THEN 1
				ELSE i.actual / i.money 
			END
			WHEN bi.mold = '采购退货单' AND b.number = o.number THEN 
			CASE 
				WHEN o.money IS NULL OR o.money = 0 THEN 1
				ELSE o.actual / o.money 
			END
			ELSE NULL
		END AS rate_payment,
		
		CASE 
			WHEN bi.mold = '采购单' AND b.number = i.number THEN i.nucleus
			WHEN bi.mold = '采购退货单' AND b.number = o.number THEN o.nucleus
			ELSE NULL
		END AS verification_status,
		
		CASE
			WHEN bi.mold = '采购单' AND b.number = i.number THEN i.data
			WHEN bi.mold = '采购退货单' AND b.number = o.number THEN o.data
		END AS data		
		
		FROM bill b
		LEFT JOIN bill_info bi 
			ON b.id = bi.pid
		LEFT JOIN buy i 
			ON bi.mold = '采购单' AND b.number = i.number
		LEFT JOIN bre o 
			ON bi.mold = '采购退货单' AND b.number = o.number
) AS myall
	)";

	// 拼接筛选条件
	SqlParams params;
	sql += queryConditionBuilder(query, params);

	//// 排序逻辑
	//sql += R"(
	//	ORDER BY 
	//		time; 
	//)";

	// 构建分页语句
	sql += " LIMIT " + std::to_string(((query->pageIndex - 1) * query->pageSize)) + "," + std::to_string(query->pageSize);

	// 执行查询
	return sqlSession->executeQuery<PtrPitrViewDO>(sql, PtrProductInventoryTransactionsReportWrapper(), params);
}