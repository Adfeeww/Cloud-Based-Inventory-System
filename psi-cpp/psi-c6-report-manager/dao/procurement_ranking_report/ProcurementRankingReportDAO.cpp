#include "dao/procurement_ranking_report/ProcurementRankingReportDAO.h"
#include "dao/procurement_ranking_report/ProcurementRankingReportMapper.h"
#include "stdafx.h"

std::string ProcurementRankingDAO::parseGoodsIds()
{
	if (rankingGoodsIds.empty())	return "";

	std::string goodsIds;
	goodsIds += '(';
	for (auto id : rankingGoodsIds)
	{
		goodsIds += '\'' + id + '\'' + ',';
	}
	goodsIds.pop_back();
	goodsIds += ')';
	return goodsIds;
}

std::string ProcurementRankingDAO::parseDetailIds(const std::string& type)
{
	if (detailIdsByType[type].empty())	return "";
	std::string ids;
	ids += '(';
	for (auto id : detailIdsByType[type])
	{
		if (id.find(',') != std::string::npos)
		{
			std::stringstream ss(id);
			std::string token;
			while (std::getline(ss, token, ','))	ids += '\'' + token + '\'' + ',';
		}
		else
			ids += '\'' + id + '\'' + ',';
	}
	ids.pop_back();
	ids += ')';
	return ids;
}


std::string ProcurementRankingDAO::queryConditionBuilder(const ProcurementRankingQuery::Wrapper& query, SqlParams& params)
{
	stringstream sqlCondition;
	sqlCondition << " WHERE";
	if (!query->name->empty())
	{
		sqlCondition << " (name LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->name.getValue("") + "%");
		sqlCondition << " OR py LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->name.getValue("") + "%");
		sqlCondition << ")";
		//std::cout<<"输出名称为" << query->name.get()->c_str() << std::endl;
	}
	if (!query->number->empty())
	{
		if (!query->name->empty()) {
			sqlCondition << " AND number LIKE ?";
		} else {
			sqlCondition << " number LIKE ?";
		}
		SQLPARAMS_PUSH(params, "s", std::string, "%" + query->number.getValue("") + "%");
	}
	if (query->name->empty() && query->number->empty())
	{
		//std::cout << "123123123123123ws you father" << std::endl;
		sqlCondition << " 1=1";
	}
	//std::cout << sqlCondition.str();
	return sqlCondition.str();
}

std::string ProcurementRankingDAO::queryConditionBuilder_2(const ProcurementRankingQuery::Wrapper& query, SqlParams& params)
{
	stringstream sqlCondition;
	sqlCondition<< " AND class.examine = 1 ";
	if (query->startTime)
	{
		sqlCondition << " AND class.time>=?";
		SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")+" 00:00:00");
	}
	if (query->endTime)
	{
		sqlCondition << " AND class.time<=?";
		SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")+" 23:59:59");
	}
	return sqlCondition.str();
}

uint64_t ProcurementRankingDAO::count(const ProcurementRankingQuery::Wrapper& query)
{
	SqlParams params;
	stringstream sql;
	//首先获取商品ID列表
	selectGoodsData(query);

	std::string goodsIds = parseGoodsIds();
	if (goodsIds.empty()) {
		// 如果没有商品ID，返回0避免SQL语法错误
		return 0;
	}

	sql << "	 SELECT count(*) as count\
		FROM(\
			SELECT count(*)\
			FROM(\
				SELECT goods, attr, SUM(nums) as nums\
				FROM buy_info info\
				JOIN buy class ON info.pid = class.id";
	sql << " WHERE info.goods IN" << goodsIds << " AND class.examine = 1";
	sql << queryConditionBuilder_2(query,params);

	sql << "		GROUP BY goods, attr\
				UNION ALL\
				SELECT goods, attr, SUM(-nums) as nums\
				FROM bre_info info\
				JOIN bre class ON info.pid = class.id";
	sql << " WHERE info.goods IN"<<goodsIds<<" AND class.examine = 1";
	sql << queryConditionBuilder_2(query, params);
	sql<<"		GROUP BY goods, attr\
			) as f\
			GROUP BY goods, attr\
		) as nodcloud";

	//std::cout << sql.str()<<std::endl;
	/*测试数据*/
	//rankingGoodsIds.push_back( "G001");
	//rankingGoodsIds.push_back("G002");
	//rankingGoodsIds.push_back("G003");
	//rankingGoodsIds.push_back("G004");
	//isGoodsSelected = true;
	// 排名数据查询
	//selectRankingData(query);
	// 详细数据查询
	//selectDetailData(query);
	// 详细数据查询
	//detailIdsByType["buy"].emplace_back("BI006");
	//detailIdsByType["buy"].emplace_back("BI001");
	//detailIdsByType["bre"].emplace_back("RI001");
	//detailIdsByType["bre"].emplace_back("RI006");
	//selectCostData("bre");
	// 详细数据查询
	//auto data = selectWithPage(query);
	//for (auto f : data)
	//{
		//std::cout << f.get()->getAttr()<<" "<<f.get()->getBct()<<" "<<f.get()->getDsc()<<" "<<f.get()->getName()<<" "<<f.get()->getNumber()<<" "<<f.get()->getNums()<<" "<<f.get()->getTat()<<" " << f.get()->getTpt() << " "<<f.get()->getUct()<<" "<<f.get()->getUnit()<<" "<<std::endl;
		//std::cout << f.get()->getName() << " " << f.get()->getAttr() << " " << f.get()->getNumber() << " " << f.get()->getSpec() << " " << f.get()->getUnit() << " " << f.get()->getNums() << " " << f.get()->getDsc() << " " << f.get()->getTat() << " " << f.get()->getTpt() << " " << f.get()->getUct() << " " << f.get()->getBct();
	//}
	//---------------------------------------//
	//std::cout << sql.str() << std::endl;
	return sqlSession->executeQueryNumerical(sql.str(), params);

}

std::list<PtrProcurementRankingViewDO> ProcurementRankingDAO::selectWithPage(const ProcurementRankingQuery::Wrapper& query)
{
	std::list<PtrProcurementRankingViewDO>data;
	//1.查询商品信息
	if(rankingGoodsIds.empty())	selectGoodsData(query);
	//2.查询排名信息
	auto rankingData=selectRankingData(query);
	//3.再次查询商品信息(补全缺失商品)
	auto goodsData= selectGoodsData(query);
	//4.查询详细数据
	auto detailData = selectDetailData(query);
	//5.查询buy成本
	auto buyCostData = selectCostData("buy");
	//6.查询bre成本
	auto breCostData = selectCostData("bre");
	//7.组装数据
	for (auto it : rankingData)
	{
		// 创建视图对象
		PtrProcurementRankingViewDO viewDO = std::make_shared<ProcurementRankingViewDO>();

		// 获取商品ID和属性
		std::string goodsId = it->getGoods();
		std::string attr = it->getAttr();
		double nums = it->getNums();

		// 设置基础属性
		viewDO->setAttr(attr);
		viewDO->setNums(nums);

		// 查找商品数据
		auto goodsIt = std::find_if(goodsData.begin(), goodsData.end(),
			[&goodsId](const PtrGoodsDataDO& goods) {
				return goods->getId() == goodsId;
			});

		if (goodsIt != goodsData.end()) {
			viewDO->setName((*goodsIt)->getName());
			viewDO->setNumber((*goodsIt)->getNumber());
			viewDO->setSpec((*goodsIt)->getSpec());
			viewDO->setUnit((*goodsIt)->getUnit());
		}

		// 查找buy和bre的详细数据
		auto buyDetailIt = std::find_if(detailData.begin(), detailData.end(),
			[&goodsId, &attr](const PtrDetailDataDO& detail) {
				return detail->getGoods() == goodsId && detail->getAttr() == attr && detail->getType() == "buy";
			});

		auto breDetailIt = std::find_if(detailData.begin(), detailData.end(),
			[&goodsId, &attr](const PtrDetailDataDO& detail) {
				return detail->getGoods() == goodsId && detail->getAttr() == attr && detail->getType() == "bre";
			});

		// 计算折扣额、税额、价税合计
		double dsc = 0.0, tat = 0.0, tpt = 0.0;

		if (buyDetailIt != detailData.end()) {
			dsc += (*buyDetailIt)->getDsc();
			tat += (*buyDetailIt)->getTat();
			tpt += (*buyDetailIt)->getTpt();
		}

		if (breDetailIt != detailData.end()) {
			dsc -= (*breDetailIt)->getDsc();
			tat -= (*breDetailIt)->getTat();
			tpt -= (*breDetailIt)->getTpt();
		}

		viewDO->setDsc(dsc);
		viewDO->setTat(tat);
		viewDO->setTpt(tpt);

		// 计算总成本 = 采购成本 - 退货成本

		double totalCost = 0.0;

		auto buyCostIt = std::find_if(buyCostData.begin(), buyCostData.end(),
			[&goodsId,attr](const PtrCostDataDO& cost) {
				return cost->getGoods() == goodsId && cost->getAttr() == attr;
			});

		//for (auto f : buyCostData)
		//{
		//
		//		std::cout << std::endl << " " <<f->getGoods() << std::endl;
		//}

		while (buyCostIt != buyCostData.end())
		{
			//std::cout << std::endl << "I am " << goodsId << "  " << std::endl;
			totalCost += (*buyCostIt)->getBct();
			buyCostIt++;
			buyCostIt= std::find_if(buyCostIt, buyCostData.end(),
				[&goodsId, attr](const PtrCostDataDO& cost) {
					return cost->getGoods() == goodsId && cost->getAttr() == attr;
				});
		}

		auto breCostIt = std::find_if(breCostData.begin(), breCostData.end(),
			[&goodsId,attr](const PtrCostDataDO& cost) {
				return cost->getGoods() == goodsId  &&  cost->getAttr() == attr;
			});

		while (breCostIt != breCostData.end())
		{
			//std::cout << std::endl << "I am ber" << goodsId << "  " << std::endl;
			totalCost -= (*breCostIt)->getBct();
			breCostIt++;
			breCostIt= std::find_if(breCostIt, breCostData.end(),
				[&goodsId, attr](const PtrCostDataDO& cost) {
					return cost->getGoods() == goodsId && cost->getAttr() == attr;
				});
		}

		viewDO->setBct(totalCost);

		if (nums > 0) {
			double unitCost = std::abs(totalCost / nums);
			viewDO->setUct(unitCost);
		} else {
			viewDO->setUct(0.0);
		}

		// 添加到结果列表
		data.emplace_back(viewDO);
	}
	return data;
}

std::list<PtrGoodsDataDO> ProcurementRankingDAO::selectGoodsData(const ProcurementRankingQuery::Wrapper& query)
{
	std::string sql;
	SqlParams params;
	std::list<PtrGoodsDataDO> data;
	sql = "SELECT id,name,number,spec,unit FROM goods";
	if (!isGoodsSelected)
	{
		sql += queryConditionBuilder(query, params);
		//std::cout << sql << std::endl;//???????
		data = sqlSession->executeQuery<PtrGoodsDataDO>(sql, PtrGoodsDataMapper(), params);
		//std::cout << sql<<std::endl;
		for (auto it = data.begin(); it != data.end(); it++)
		{
			//std::cout << it->get()->getId() << " " << it->get()->getName() << " " << it->get()->getNumber() << " " << it->get()->getSpec() << std::endl;
			rankingGoodsIds.emplace_back(it->get()->getId());
		}
		isGoodsSelected = true;
	}
	else
	{
		if (rankingGoodsIds.empty())
		{
			return data;
		}
		std::string sqlCondition = parseGoodsIds();
		//std::cout << sqlCondition << std::endl; //???????
		sql += " WHERE id IN"+sqlCondition;
		data = sqlSession->executeQuery<PtrGoodsDataDO>(sql, PtrGoodsDataMapper(), params);
		//std::cout << sql;
		//for (auto it = data.begin(); it != data.end(); it++)
		//{
		//	std::cout << it->get()->getId() << " " << it->get()->getName() << " " << it->get()->getNumber() << " " << it->get()->getSpec() << std::endl;
		//}

	}
	return data;
}

std::list<PtrRankingDataDO> ProcurementRankingDAO::selectRankingData(const ProcurementRankingQuery::Wrapper& query)
{
	std::stringstream sql;
	SqlParams params;
	std::string goodsIds = parseGoodsIds();
	if (goodsIds.empty()) {
		return std::list<PtrRankingDataDO>();
	}
	sql << "SELECT goods,attr,SUM(nums) as nums FROM(\
		SELECT goods, attr, SUM(nums) as nums\
		FROM buy_info info\
		JOIN buy class ON info.pid = class.id WHERE info.goods IN"<<goodsIds;
	sql << queryConditionBuilder_2(query, params);
	sql << "  GROUP BY goods,attr\
		UNION ALL\
		SELECT goods, attr, SUM(-nums) as nums\
		FROM bre_info info\
		JOIN bre class ON info.pid = class.id WHERE info.goods IN" << goodsIds;
	sql << queryConditionBuilder_2(query, params);
	sql << "      GROUP BY goods,attr\
		)as ranking\
		GROUP BY goods, attr\
		ORDER BY nums DESC";
	sql <<" LIMIT " << (std::to_string(((query->pageIndex - 1) * query->pageSize)) + "," + std::to_string(query->pageSize));
	std::list<PtrRankingDataDO> data= sqlSession->executeQuery<PtrRankingDataDO>(sql.str(), PtrRankingDataMapper(), params);
	auto it = data.begin();

	rankingGoodsIds.clear();
	for (it=data.begin(); it!=data.end(); it++)
	{
		rankingGoodsIds.emplace_back(it->get()->getGoods());
	}
	//std::cout<<std::endl<<"I am ranking" << sql.str()<<std::endl;
	return data;
}

std::list<PtrDetailDataDO> ProcurementRankingDAO::selectDetailData(const ProcurementRankingQuery::Wrapper& query)
{
	std::stringstream sql;
	SqlParams params;
	std::string goodsIds = parseGoodsIds();
	if (goodsIds.empty()) {

		return std::list<PtrDetailDataDO>();
	}
	sql << "SELECT * FROM(\
		SELECT 'buy' as type, goods, attr, GROUP_CONCAT(info.id) as id, SUM(dsc) as dsc, SUM(tat) as tat, SUM(tpt) as tpt\
		FROM buy_info info\
		JOIN buy class ON info.pid = class.id WHERE info.goods IN"<<goodsIds;
	sql << queryConditionBuilder_2(query, params);
	sql<<"  GROUP BY goods,attr\
		UNION ALL\
		SELECT 'bre' as type, goods, attr, GROUP_CONCAT(info.id) as id, SUM(dsc) as dsc, SUM(tat) as tat, SUM(tpt) as tpt\
		FROM bre_info info\
		JOIN bre class ON info.pid = class.id WHERE info.goods IN"  << goodsIds;
	sql << queryConditionBuilder_2(query, params);
	sql << "  GROUP BY goods,attr\
		)as details";
	auto data=  sqlSession->executeQuery<PtrDetailDataDO>(sql.str(), PtrDetailDataMapper(), params);

	for (auto it : data)
	{
		if (it->getType() == "buy")
		{
			detailIdsByType["buy"].emplace_back(it->getId());
		}
		else if (it->getType() == "bre")
		{
			detailIdsByType["bre"].emplace_back(it->getId());
		}
	}
	return data;
}

std::list<PtrCostDataDO> ProcurementRankingDAO::selectCostData(const std::string& type)
{
	std::stringstream sql;
	std::string detailIds = parseDetailIds(type);
	if (detailIds.empty()) {
		return std::list<PtrCostDataDO>();
	}
	sql << " SELECT type,info,goods,attr,nums,bct\
		FROM summary\
		WHERE type = "<<"'"<<type<<"'"<<"\
		AND info IN" << detailIds;
	//std::cout << sql.str();
	return sqlSession->executeQuery<PtrCostDataDO>(sql.str(), PtrCostDataMapper());
}