#include "PurchasePaymentsReportDAO.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include "PurchasePaymentsReportMapper.h"


/**
 * 商品收发明细表
* 
 * 使用的数据库表：summary（收发统计表），goods（商品），custom（客户）
 * 查询条件:
 */
std::list<PtrPprViewDO> PurchasePaymentsReportDAO::selectWithPage(const PurchasePaymentsReportQuery::Wrapper& query, uint32_t pageIndex, uint32_t pageSize)
{


	SqlParams params;                  // SQL参数容器
	std::stringstream sql;             // 动态构建SQL

	// 1. 核心联表SQL（summary + goods + customer）
	// 关联说明：
	// - summary（收发统计）: 核心交易数据（单据时间、数量、成本）
	// - goods（商品）: 获取商品名称
	// - customer（客户）: 获取往来单位（客户名称）和所属组织（客户frame）
	sql << R"(
        SELECT 
			s.id AS id,
		    s.type AS bill_type,         
		    w.frame AS frame,        
		    w.contacts AS associated_companies,         
		    s.time AS time,         
		    s.class AS number,         
		    s.goods AS goods,            
		    s.attr AS attr,            
		    s.warehouse AS warehouse,                    
		    g.unit AS unit,
				
				CASE 
						WHEN  s.direction = 1 THEN s.bct
						ELSE	0		
				END AS stock_receiptUct,													 
			  CASE 
						WHEN  s.direction = 1 THEN s.nums
						ELSE	0		
				END AS stock_receiptUns,
				CASE 
						WHEN  s.direction = 1 THEN s.nums * s.bct
						ELSE	0
				END AS stock_receiptBct,
				
				CASE 
						WHEN  s.direction = 0 THEN s.bct
						ELSE	0		
				END AS stock_issueUct,											 
			  CASE 
						WHEN  s.direction = 0 THEN s.nums
						ELSE	0		
				END AS stock_issueUns,
				CASE 
						WHEN  s.direction = 0 THEN s.nums * s.bct
						ELSE	0
				END AS stock_issueBct,
				
				s.bct AS summaryUct,											 
			  s.nums AS summaryUns,
				s.nums * s.bct AS summaryBct
				
		FROM summary s
		LEFT JOIN goods g ON s.goods = g.id
		LEFT JOIN warehouse w ON s.warehouse = w.id
    )";

	// 2. 动态构建WHERE条件（根据查询界面输入）
	std::stringstream whereClause;
	if (query->goods && !query->goods.getValue("").empty()) {
		whereClause << " AND g.name LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->goods.getValue("") + "%");
	}
	if (query->warehouse_information && !query->warehouse_information.getValue("").empty()) {
		whereClause << " AND s.warehouse LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->warehouse_information.getValue("") + "%");
	}
	if (!query->start_date.getValue("").empty()) {
		whereClause << " AND s.time >= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
	}
	if (!query->end_date.getValue("").empty()) {
		whereClause << " AND s.time <= ?";
		std::string endTime = query->end_date.getValue("") + " 23:59:59";
		SQLPARAMS_PUSH(params, "s", std::string, endTime);
	}
	if (!query->bill_type.getValue("").empty()) {
		whereClause << " AND s.type = ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->bill_type.getValue("") + "%");
	}

	sql << whereClause.str();  // 拼接WHERE条件到SQL

	//// 3. 排序逻辑（支持动态排序字段，防SQL注入）
	//if (!query.sort_field.getValue().empty()) {
	//	// 仅允许排序指定字段（避免恶意输入）
	//	const std::set<std::string> allowedFields = {
	//		"documentTime", "goodsName", "warehouse", "quantity", "totalAmount"
	//	};
	//	if (allowedFields.count(query.sort_field.getValue())) {
	//		sql << " ORDER BY " << query.sort_field.getValue() << " "
	//			<< query.sort_order.getValue();  // 升序/降序
	//	}
	//	else {
	//		sql << " ORDER BY s.time DESC";  // 默认按单据时间倒序
	//	}
	//}
	//else {
	//	sql << " ORDER BY s.time DESC";  // 默认排序
	//}

	//// 4. 分页逻辑（LIMIT/OFFSET）
	//if (query.page_index.getValue() > 0 && query.page_size.getValue() > 0) {
	//	int offset = (query.page_index.getValue() - 1) * query.page_size.getValue();
	//	sql << " LIMIT ? OFFSET ?";
	//	params.push_back({ "i", std::to_string(query.page_size.getValue()) });  // 每页条数
	//	params.push_back({ "i", std::to_string(offset) });                       // 偏移量
	//}

	// 5. 执行查询（通过Mapper映射结果到DO对象）
	return sqlSession->executeQuery<PtrPprViewDO>(sql.str(), PtrPurchasePaymentsReportWrapper(), params);


	/*std::stringstream sql;

	sql << R"(
		SELECT
			summary.type,
			custom.frame,
			custom.name,
			summary.time,
			summary.class,
			summary.goods,
			summary.attr,
			summary.warehouse,
			goods.unit
		FROM buy
		INNER JOIN summary ON record.goods = goods.name
	)";



	return sqlSession->executeQuery<PtrPprViewDO>(sql.str(), PtrPurchasePaymentsReportWrapper(), params);*/
}


// count：统计符合条件的商品数量（用于分页总数）
uint64_t PurchasePaymentsReportDAO::count(const PurchasePaymentsReportQuery::Wrapper& query)
{
	SqlParams params;
	std::stringstream sql;

	// 核心SQL：统计联表后的记录数
	sql << R"(
        SELECT COUNT(DISTINCT s.id)  -- 去重统计summary表记录
        FROM summary s
        INNER JOIN goods g ON s.goods = g.id
        INNER JOIN customer c ON s.class = c.id
        WHERE s.is_deleted = 0
    )";

	// 复用`selectWithPage`的WHERE条件（避免重复代码）
	std::stringstream whereClause;
	if (query->goods && !query->goods.getValue("").empty()) {
		whereClause << " AND g.name LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->goods.getValue("") + "%");
	}
	if (query->warehouse_information && !query->warehouse_information.getValue("").empty()) {
		whereClause << " AND s.warehouse LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->warehouse_information.getValue("") + "%");
	}
	if (!query->start_date.getValue("").empty()) {
		whereClause << " AND s.time >= ?";
		SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
	}
	if (!query->end_date.getValue("").empty()) {
		whereClause << " AND s.time <= ?";
		std::string endTime = query->end_date.getValue("") + " 23:59:59";
		SQLPARAMS_PUSH(params, "s", std::string, endTime);
	}
	if (!query->bill_type.getValue("").empty()) {
		whereClause << " AND s.type = ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->bill_type.getValue("") + "%");
	}

	sql << whereClause.str();

	// 执行查询并返回数值
	return sqlSession->executeQueryNumerical(sql.str(), params);
}