#ifndef PROCUREMENT_RANKING_REPORT_DAO_H
#define PROCUREMENT_RANKING_REPORT_DAO_H
#include "BaseDAO.h"
#include "domain/query/procurement_ranking_report/ProcurementRankingReportQuery.h"
#include "domain/do/procurement_ranking_report/ProcurementRankingReportDO.h"

class ProcurementRankingDAO:public BaseDAO
{

	using CompositeKey = std::pair<std::string, std::string>;

public:
	//获取数据条数
	uint64_t count(const ProcurementRankingQuery::Wrapper& query);

	//获取分页查询数据，以ProcurementRankingViewDO形式返回
	std::list<PtrProcurementRankingViewDO> selectWithPage(const ProcurementRankingQuery::Wrapper& query); private:

private:

	//解析商品ID缓存为字符串,形如('G001','G002',...)
	inline std::string parseGoodsIds();

	//解析 参数为"buy"或者"bre"
	inline std::string parseDetailIds(const std::string& type);

	/*
	* @brief 查询条件构建
	* @details 用于GoodsData数据查询
	* @returns 返回条件语句
	*/
	inline std::string queryConditionBuilder(const ProcurementRankingQuery::Wrapper& query, SqlParams& params);

	/*
	* @brief 查询条件构建
	* @details 用于RankingData,DetailData数据查询
	* @note 注意: buy_info,bre_info别名为info,buy和bre表别名为class
	* @returns 用于返回条件语句
	*/
	inline std::string queryConditionBuilder_2(const ProcurementRankingQuery::Wrapper& query, SqlParams& params);

	/*
	* @brief 查询商品数据
	* @details 将查询到的商品ID缓存到rankingGoodsIds中，当执行seletRankingData会更新缓存
	* @param query:查询条件
	* @param GoodsCache 商品信息缓存
	* @returns 返回list
	*/
	std::list<PtrGoodsDataDO> selectGoodsData(const ProcurementRankingQuery::Wrapper& query);

	//查询RankingData,会更新商品ID缓存
	std::list<PtrRankingDataDO> selectRankingData(const ProcurementRankingQuery::Wrapper& query);

	/*
	* @brief 查询详细数据
	* @param query:查询条件
	* @param DetailCache:储存查询缓存的容器，key值对应字段'goods'和'attr'的组合，value对应详细数据
	*/
	std::list<PtrDetailDataDO> selectDetailData(const ProcurementRankingQuery::Wrapper& query);

	//查询buy和bre的CostData
	std::list<PtrCostDataDO> selectCostData(const std::string &type);

private:

	//商品ID缓存
	std::vector<std::string>rankingGoodsIds;
	//订单ID缓存 key:类型(buy或bre) value对应ID
	std::unordered_map<std::string, std::vector<std::string>>detailIdsByType;
	//判断商品ID缓存是否被注入
	bool isGoodsSelected = false;
};
#endif
