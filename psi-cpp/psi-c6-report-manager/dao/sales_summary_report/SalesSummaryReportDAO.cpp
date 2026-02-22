#include "SalesSummaryReportDAO.h"
#include "stdafx.h"
#include "SalesSummaryReportMapper.h"
#include <sstream>

using std::string;
using std::stringstream;

// （头文件声明的占位实现 —— 本实现中未被直接使用，但为避免链接错误保留）
std::string SalesSummaryReportDAO::buildUnionAllBaseSql() {
    return std::string();
}

/*
 * 为“销售行（sell_info + sell）”构建 WHERE 子句并把 params push 进去
 * 注意：goods 使用模糊匹配 LIKE %...%
 */
std::string SalesSummaryReportDAO::buildSaleWhere(const SalesSummaryReportQuery::Wrapper& query, SqlParams& params) {
    stringstream where;
    where << " WHERE 1=1";

    // 商品名称（模糊匹配）
    if (query->goods && !query->goods.getValue("").empty()) {
        where << " AND si.goods LIKE ?";
        std::string goodsParam = "%" + query->goods.getValue("") + "%";
        SQLPARAMS_PUSH(params, "s", std::string, goodsParam);
    }

    // 仓库
    if (query->warehouse && !query->warehouse.getValue("").empty()) {
        where << " AND si.warehouse = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->warehouse.getValue(""));
    }

    // 销售时间范围（应用于 sell.time）
    if (query->start_date && !query->start_date.getValue("").empty()) {
        where << " AND s.time >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
    }
    if (query->end_date && !query->end_date.getValue("").empty()) {
        where << " AND s.time <= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
    }

    // 查询方式（mode）：0 基本；1 客户；2 用户；3 关联人员
    int mode = query->according.getValue(0);
    if (mode == 1) {
        if (query->customer && !query->customer.getValue("").empty()) {
            where << " AND s.customer = ?";
            SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue(""));
        }
    }
    else if (mode == 2) {
        if (query->user && !query->user.getValue("").empty()) {
            where << " AND s.user = ?";
            SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
        }
    }
    else if (mode == 3) {
        if (query->people && !query->people.getValue("").empty()) {
            where << " AND s.people = ?";
            SQLPARAMS_PUSH(params, "s", std::string, query->people.getValue(""));
        }
    }

    return where.str();
}

/*
 * 为“退货-only 行（sre_info + sre，但没有对应 sell）”构建 WHERE 子句并把 params push 进去
 * 注意：goods 使用模糊匹配 LIKE %...%
 * 该函数返回的是可以直接追加在已存在 "WHERE s.id IS NULL" 后面的子句（即以 " AND ..." 开头）
 */
std::string SalesSummaryReportDAO::buildReturnWhere(const SalesSummaryReportQuery::Wrapper& query, SqlParams& params) {
    stringstream where;
    // 因为外部已经写了 "WHERE s.id IS NULL"，这里以 " AND ..." 开头追加条件
    where << " AND 1=1";


    //std::string goodsVal = (query->goods ? query->goods.getValue("") : std::string());
    //std::cout << "buildReturnWhere内部: goods='" << goodsVal << "'" << std::endl;


    // 商品名称（模糊匹配）
    if (query->goods && !query->goods.getValue("").empty()) {
        where << " AND sri.goods LIKE ?";
        std::string goodsParam = "%" + query->goods.getValue("") + "%";

        std::cout << "goodsParam= '" << goodsParam << "'" << std::endl;

        SQLPARAMS_PUSH(params, "s", std::string, goodsParam);

        

    }

    // 仓库
    if (query->warehouse && !query->warehouse.getValue("").empty()) {
        where << " AND sri.warehouse = ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->warehouse.getValue(""));
    }

    // 退货时间范围（应用于 sre.time，通过 JOIN sre 获取）
    if (query->start_date && !query->start_date.getValue("").empty()) {
        where << " AND sre.time >= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->start_date.getValue(""));
    }
    if (query->end_date && !query->end_date.getValue("").empty()) {
        where << " AND sre.time <= ?";
        SQLPARAMS_PUSH(params, "s", std::string, query->end_date.getValue(""));
    }

    // 查询方式（mode）：对 return-only 行使用 sre 表字段进行过滤
    int mode = query->according.getValue(0);
    if (mode == 1) {
        if (query->customer && !query->customer.getValue("").empty()) {
            where << " AND sre.customer = ?";
            SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue(""));
        }
    }
    else if (mode == 2) {
        if (query->user && !query->user.getValue("").empty()) {
            where << " AND sre.user = ?";
            SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
        }
    }
    else if (mode == 3) {
        if (query->people && !query->people.getValue("").empty()) {
            where << " AND sre.people = ?";
            SQLPARAMS_PUSH(params, "s", std::string, query->people.getValue(""));
        }
    }

    return where.str();
}

std::list<SalesSummaryReportDO> SalesSummaryReportDAO::selectWithPage(const SalesSummaryReportQuery::Wrapper& query) {
    //std::cout << "调用DAO分页查询函数" << std::endl;

    stringstream sql;
    SqlParams params;

    // 第一部分：销售明细（可能有对应退货，通过 LEFT JOIN sre_info 整合）
    string firstSelect = R"(
        ( SELECT
            si.goods,
            si.attr,
            si.warehouse,
            si.unit,
            si.price AS sell_price,
            si.nums  AS sell_nums,
            si.total AS sell_total,
            sri.price AS return_price,
            sri.nums  AS return_nums,
            sri.total AS return_total,
            (COALESCE(si.nums,0) - COALESCE(sri.nums,0)) AS total_nums,
            (COALESCE(si.total,0) - COALESCE(sri.total,0)) AS total_amount
          FROM sell_info si
          JOIN sell s ON s.id = si.pid
          LEFT JOIN sre_info sri
            ON sri.source = s.id
           AND sri.goods = si.goods
        )";

    // 第二部分：没有对应 sell 的退货明细（退货字段展示，销售字段为 0）
    string secondSelect = R"(
        ( SELECT
            sri.goods,
            sri.attr,
            sri.warehouse,
            sri.unit,
            0 AS sell_price,
            0 AS sell_nums,
            0 AS sell_total,
            sri.price AS return_price,
            sri.nums  AS return_nums,
            sri.total AS return_total,
            (0 - COALESCE(sri.nums,0)) AS total_nums,
            (0 - COALESCE(sri.total,0)) AS total_amount
          FROM sre_info sri
          LEFT JOIN sell s ON s.id = sri.source
          JOIN sre ON sre.id = sri.pid
          WHERE s.id IS NULL
        )";

    // 构建并推入 sale 部分的 WHERE（模糊匹配 goods）
    string saleWhere = buildSaleWhere(query, params);

    // 构建并推入 return-only 部分的 WHERE（模糊匹配 goods），返回以 " AND ..." 开头
    string returnWhere = buildReturnWhere(query, params);

    // ------------- 修复点：正确把 returnWhere 插入到第二子查询内部 -------------
    // 移除 firstSelect / secondSelect 末尾的 ')'，以便在内部追加条件后再补上 ')'
    if (!firstSelect.empty() && firstSelect.back() == ')') {
        firstSelect.pop_back(); // 移除末尾 ')'
    }
    if (!secondSelect.empty() && secondSelect.back() == ')') {
        secondSelect.pop_back(); // 移除末尾 ')'
    }

    // 拼接：firstSelect + saleWhere + ) UNION ALL secondSelect + returnWhere + )
    sql << firstSelect << " " << saleWhere << " ) UNION ALL " << secondSelect << " " << returnWhere << " )";

    // 添加分页（如果有）
    if (query->pageIndex && query->pageSize) {
        int pageIndex = query->pageIndex.getValue(1);
        int pageSize = query->pageSize.getValue(20);
        int offset = (pageIndex - 1) * pageSize;

        sql << " LIMIT ?, ?";
        SQLPARAMS_PUSH(params, "i", int, offset);
        SQLPARAMS_PUSH(params, "i", int, pageSize);
    }

    // 执行并返回
    auto test = sqlSession->executeQuery<SalesSummaryReportDO>(sql.str(), SalesSummaryReportMapper(), params);

    /*if (!test.empty()) {
        std::cout << "list 不为空" << std::endl;
    }
    else {
        std::cout << "list为空！" << std::endl;
    }*/
    return test;
    //return sqlSession->executeQuery<SalesSummaryReportDO>(sql.str(), SalesSummaryReportMapper(), params);
}

uint64_t SalesSummaryReportDAO::getCount(const SalesSummaryReportQuery::Wrapper& query) {

    //std::cout << "调用count函数" << std::endl;
    
    //std::string goodsVal = (query->goods ? query->goods.getValue("") : std::string());
    //std::cout << "[DEBUG] buildSaleWhere: goods='" << goodsVal << "'" << std::endl;

    SqlParams params;

    // 与 selectWithPage 保持一致的两个子查询模板（不含 LIMIT）
    string firstSelect = R"(
        ( SELECT
            si.goods,
            si.attr,
            si.warehouse,
            si.unit,
            si.price AS sell_price,
            si.nums  AS sell_nums,
            si.total AS sell_total,
            sri.price AS return_price,
            sri.nums  AS return_nums,
            sri.total AS return_total,
            (COALESCE(si.nums,0) - COALESCE(sri.nums,0)) AS total_nums,
            (COALESCE(si.total,0) - COALESCE(sri.total,0)) AS total_amount
          FROM sell_info si
          JOIN sell s ON s.id = si.pid
          LEFT JOIN sre_info sri
            ON sri.source = s.id
           AND sri.goods = si.goods
        )";

    string secondSelect = R"(
        ( SELECT
            sri.goods,
            sri.attr,
            sri.warehouse,
            sri.unit,
            0 AS sell_price,
            0 AS sell_nums,
            0 AS sell_total,
            sri.price AS return_price,
            sri.nums  AS return_nums,
            sri.total AS return_total,
            (0 - COALESCE(sri.nums,0)) AS total_nums,
            (0 - COALESCE(sri.total,0)) AS total_amount
          FROM sre_info sri
          LEFT JOIN sell s ON s.id = sri.source
          JOIN sre ON sre.id = sri.pid
          WHERE s.id IS NULL
        )";

    // 构建 WHERE 并把参数 push 到 params（顺序与 selectWithPage 保持一致）

    
    string saleWhere = buildSaleWhere(query, params);
    /*if (strPtr) {
        std::cout << "buildSaleWhere填充完成后: param='" << *strPtr << "'" << std::endl;
    }*/
    string returnWhere = buildReturnWhere(query, params);


    // ------------- 同样修复拼接，保证 returnWhere 在第二子查询内部 -------------
    if (!firstSelect.empty() && firstSelect.back() == ')') {
        firstSelect.pop_back();
    }
    if (!secondSelect.empty() && secondSelect.back() == ')') {
        secondSelect.pop_back();
    }

    stringstream sql;
    sql << "SELECT COUNT(*) FROM (";
    sql << firstSelect << " " << saleWhere << "\n ) UNION ALL " << secondSelect << " " << returnWhere << ")\n ) AS t";



    return sqlSession->executeQueryNumerical(sql.str(), params);
}

