
#include "InventoryBalanceReportDAO.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include "InventoryBalanceReportMapper.h"

// -----------------------------
// selectWithPage：商品库存余额表
// 说明：
// - 按照提供的 SQL 思路：使用 CTE 先计算每个商品的库存余额（数量、总成本）
// - 表：summary（收发统计表）、goods（商品表）、warehouse（仓库表）
// - 过滤条件：
//   end_date（截止日期，包含当天 23:59:59）
//   product_name（商品名称模糊匹配，单选：用 LIKE 匹配，可选）
//   warehouse_names（仓库名称精确匹配，多选：用 IN 列表，可选）

std::list<InventoryBalanceReportViewDOPtr>
InventoryBalanceReportDAO::selectWithPage(const InventoryBalanceReportQuery::Wrapper& query)
{
	SqlParams params;

	std::stringstream sql;
	
	// CTE: mov - 计算每个商品的库存余额
	sql << "WITH mov AS (\n";
	sql << "  /* 以 summary(收发统计表)为准,按方向合并数量/成本的正负号\n";
	sql << "     direction: 1=入库(+),0=出库(-)\n";
	sql << "     nums: 基础数量\n";
	sql << "     bct: 该笔收/发对应的基础成本金额\n";
	sql << "  */\n";
	sql << "  SELECT\n";
	sql << "    s.warehouse,\n";
	sql << "    s.goods,\n";
	sql << "    SUM(CASE WHEN s.direction=1 THEN s.nums ELSE -s.nums END)      AS qty,\n";
	sql << "    SUM(CASE WHEN s.direction=1 THEN s.bct  ELSE -s.bct  END)      AS total_cost\n";
	sql << "  FROM summary s\n";
	sql << "  JOIN goods g       ON g.id = s.goods\n";
	sql << "  JOIN warehouse w   ON w.id = s.warehouse\n";
	sql << "  WHERE 1=1\n";
	
	// 时间筛选：截止到 end_date 当天（含 23:59:59）
	// 注意：summary.time 字段是 datetime 类型，直接使用字符串比较
	if (query->end_date) {
		std::string endDateTime = query->end_date.getValue("") + " 23:59:59";
		sql << "    AND s.time <= ?\n";
		SQLPARAMS_PUSH(params, "s", std::string, endDateTime);
	}
	
	// 商品名称筛选（模糊匹配，LIKE）
	if (query->product_name) {
		std::string productName = query->product_name.getValue("");
		if (!productName.empty()) {
			sql << "    AND g.name LIKE ?\n";
			std::string productLike = "%" + productName + "%";
			SQLPARAMS_PUSH(params, "s", std::string, productLike);
		}
	}
	
	// 仓库名称筛选（精确匹配，IN列表）
	if (query->warehouse_names && !query->warehouse_names->empty()) {
		sql << "    AND w.name IN (";
		auto warehouseList = query->warehouse_names;
		for (size_t i = 0; i < warehouseList->size(); ++i) {
			if (i > 0) sql << ",";
			sql << "?";
			SQLPARAMS_PUSH(params, "s", std::string, warehouseList[i]);
		}
		sql << ")\n";
	}
	
	sql << "  GROUP BY s.warehouse, s.goods\n";			//按仓库和商品分组
	sql << ")\n";
	
	// 主查询：先按商品分页，然后查询这些商品的仓库数据
	// 优化方案：使用窗口函数或子查询先获取分页的商品列表，再查询这些商品的仓库数据
	// 这样可以避免加载所有数据到内存，提高性能
	
	// 方案：先获取当前页的商品列表（使用ROW_NUMBER窗口函数）
	// 注意：先进行DISTINCT去重，再计算ROW_NUMBER，避免重复记录
	sql << ", product_list AS (\n";
	sql << "  SELECT goods_id, number, name, unit,\n";
	sql << "         ROW_NUMBER() OVER (ORDER BY name) AS rn\n";
	sql << "  FROM (\n";
	sql << "    SELECT DISTINCT g.id AS goods_id,\n";
	sql << "           g.number AS number,\n";
	sql << "           g.name AS name,\n";
	sql << "           g.unit AS unit\n";
	sql << "    FROM mov m\n";
	sql << "    JOIN goods g ON g.id = m.goods\n";
	sql << "  ) AS distinct_products\n";
	sql << ")\n";
	
	sql << ", paged_products AS (\n";
	sql << "  SELECT goods_id, number, name, unit\n";
	sql << "  FROM product_list\n";
	
	// 按商品分页（从query中获取分页信息）
	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(10);
	if (pageSize > 0) {
		uint64_t offset = (pageIndex - 1) * pageSize;
		sql << "  WHERE rn > " << offset << " AND rn <= " << (offset + pageSize) << "\n";
	}
	
	sql << ")\n";
	
	// 查询这些商品的仓库数据 一个商品对应多条记录，每条记录对应一个仓库。
	sql << "SELECT\n";
	sql << "  p.name                                   AS name,\n";
	sql << "  p.number                                 AS number,\n";
	sql << "  p.unit                                   AS unit,\n";
	sql << "  w.name                                   AS warehouse_name,\n";
	sql << "  /* 平均成本（单价）= 期末总成本 / 期末数量(数量为0时显示0.000000) */\n";
	sql << "  CASE WHEN m.qty <> 0 THEN ROUND(m.total_cost / m.qty, 6) ELSE 0 END AS cost,\n";
	sql << "  m.qty                                    AS qty,\n";
	sql << "  m.total_cost                             AS total_cost\n";
	
	sql << "FROM paged_products p\n";
	sql << "JOIN mov m ON m.goods = p.goods_id\n";
	sql << "JOIN warehouse w ON w.id = m.warehouse\n";
	
	sql << "ORDER BY p.name, w.name\n";
	//这里传回的是所有记录,格式是 商品信息-仓库信息-仓库数据信息。其中商品信息存在大量冗余，这里面临着和应付款明细表一样的优化问题。
	//解决方案：在Service层按商品分组，将仓库数据聚合成列表。
	return sqlSession->executeQuery<InventoryBalanceReportViewDOPtr>(sql.str(), InventoryBalanceReportWrapperPtr(), params);
}

// -----------------------------
// count：统计符合条件的商品数量（用于分页总数）
uint64_t InventoryBalanceReportDAO::count(const InventoryBalanceReportQuery::Wrapper& query)
{
	SqlParams params;

	std::stringstream sql;
	
	// CTE: mov - 计算每个商品的库存余额（与selectWithPage中的逻辑一致）
	sql << "WITH mov AS (\n";
	sql << "  SELECT\n";
	sql << "    s.warehouse,\n";
	sql << "    s.goods,\n";
	sql << "    SUM(CASE WHEN s.direction=1 THEN s.nums ELSE -s.nums END)      AS qty,\n";
	sql << "    SUM(CASE WHEN s.direction=1 THEN s.bct  ELSE -s.bct  END)      AS total_cost\n";
	sql << "  FROM summary s\n";
	sql << "  JOIN goods g       ON g.id = s.goods\n";
	sql << "  JOIN warehouse w   ON w.id = s.warehouse\n";
	sql << "  WHERE 1=1\n";
	
	// 时间筛选
	// 注意：summary.time 字段是 datetime 类型，直接使用字符串比较
	if (query->end_date) {
		std::string endDateTime = query->end_date.getValue("") + " 23:59:59";
		sql << "    AND s.time <= ?\n";
		SQLPARAMS_PUSH(params, "s", std::string, endDateTime);
	}
	
	// 商品名称筛选（模糊匹配）
	if (query->product_name) {
		std::string productName = query->product_name.getValue("");
		if (!productName.empty()) {
			sql << "    AND g.name LIKE ?\n";
			std::string productLike = "%" + productName + "%";
			SQLPARAMS_PUSH(params, "s", std::string, productLike);
		}
	}
	
	// 仓库名称筛选
	if (query->warehouse_names && !query->warehouse_names->empty()) {
		sql << "    AND w.name IN (";
		auto warehouseList = query->warehouse_names;
		for (size_t i = 0; i < warehouseList->size(); ++i) {
			if (i > 0) sql << ",";
			sql << "?";
			SQLPARAMS_PUSH(params, "s", std::string, warehouseList[i]);
		}
		sql << ")\n";
	}
	
	sql << "  GROUP BY s.warehouse, s.goods\n";
	sql << ")\n";
	
	// 统计不重复的商品数量
	sql << "SELECT COUNT(DISTINCT g.id)\n";
	sql << "FROM mov m\n";
	sql << "JOIN goods g ON g.id = m.goods\n";
	sql << "JOIN warehouse w ON w.id = m.warehouse\n";
	
	// 使用executeQueryNumerical获取数值结果
	return sqlSession->executeQueryNumerical(sql.str(), params);
}
