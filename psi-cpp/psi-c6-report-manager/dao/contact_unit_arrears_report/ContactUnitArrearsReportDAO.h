#pragma once

#ifndef _CONTACT_UNIT_ARREARS_REPORT_DAO_
#define _CONTACT_UNIT_ARREARS_REPORT_DAO_
#include "BaseDAO.h"
#include "../../domain/do/contact_unit_arrears_report/ContactUnitArrearsReportDO.h"
#include "../../domain/query/contact_unit_arrears_report/ContactUnitArrearsReportQuery.h"

/**
 * 往来单位欠款表数据库操作实现
 */
class ContactUnitArrearsReportDAO : public BaseDAO
{
private:
	//************************************
	// Method:      queryConditionBuilder
	// FullName:    ContactUnitArrearsReportDAO::queryConditionBuilder
	// Access:      private 
	// Returns:     std::string 返回条件SQL语句，即WHERE部分的语句
	// Parameter:   const ContactUnitArrearsReportQuery::Wrapper& query 查询数据对象
	// Parameter:   SqlParams& params 存放查询数据的参数对象
	// Description: 查询条件构建器，根据ContactUnitArrearsReportQuery对象动态构建查询条件相关参数
	//************************************
	inline std::string queryConditionBuilder(const ContactUnitArrearsReportQuery::Wrapper& query, SqlParams& params);
public:
	// 统计数据条数
	uint64_t count(const ContactUnitArrearsReportQuery::Wrapper& query);
	// 条件分页查询数据
	std::list<ContactUnitArrearsReportViewDO> selectWithPage(const ContactUnitArrearsReportQuery::Wrapper& query);

};
#endif // _CONTACT_UNIT_ARREARS_REPORT_DAO_
