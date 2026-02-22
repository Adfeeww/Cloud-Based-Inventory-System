#pragma once

#ifndef _SalesSummaryReport_DAO_
#define _SalesSummaryReport_DAO_
#include "BaseDAO.h"
#include "../../domain/do/sales_summary_report/SalesSummaryReportDO.h"
#include "../../domain/query/sales_summary_report/SalesSummaryReportQuery.h"


class SalesSummaryReportDAO : public BaseDAO
{
public:
    // 分页查询
    std::list<SalesSummaryReportDO> selectWithPage(const SalesSummaryReportQuery::Wrapper& query);

    // 获取总记录数（用于分页计算）
    uint64_t getCount(const SalesSummaryReportQuery::Wrapper& query);

private:
    // 为“销售行（sell_info + sell）”构建 WHERE 子句并把 params push 进去
    std::string buildSaleWhere(const SalesSummaryReportQuery::Wrapper& query, SqlParams& params);

    // 为“退货-only 行（sre_info + sre，但没有对应 sell）”构建 WHERE 子句并把 params push 进去
    std::string buildReturnWhere(const SalesSummaryReportQuery::Wrapper& query, SqlParams& params);

    // 用来构建最终 union all 的基础 select（便于 getCount 复用）
    std::string buildUnionAllBaseSql();
};

#endif // !_SalesSummaryReport_DAO_H_

