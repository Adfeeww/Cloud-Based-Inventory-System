#pragma once
#ifndef _sales_ranking_report_report_TABLE_DTO_
#define _sales_ranking_report_TABLE_DTO_

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)



class SalesRankingReportDTO : public oatpp::DTO
{
	DTO_INIT(SalesRankingReportDTO, DTO);

	/**
	 * 商品名称
	 */
	DTO_FIELD(String, name);
	DTO_FIELD_INFO(name) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.name");
	}
	/**
	 * 商品编号
	 */
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.number");
	}

	/**
	 * 规格型号
	 */
	DTO_FIELD(String, spec);
	DTO_FIELD_INFO(spec) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.spec");
	}


	/**
	 * 属性
	 */
	DTO_FIELD(String, attr);
	DTO_FIELD_INFO(attr) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.attr");
	}

	/**
	 * 单位
	 */
	DTO_FIELD(String, unit);
	DTO_FIELD_INFO(unit) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.unit");
	}

	/**
	 * 数量
	 */
	DTO_FIELD(Float64, nums);
	DTO_FIELD_INFO(nums) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.nums");
	}

	/**
	 * 折扣
	 */
	DTO_FIELD(Float64, dsc);
	DTO_FIELD_INFO(dsc) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.dsc");
	}

	/**
	 * 税额
	 */
	DTO_FIELD(Float64, tat);
	DTO_FIELD_INFO(tat) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.tat");
	}

	/**
	 * 价税总和
	 */
	DTO_FIELD(Float64, tpt);
	DTO_FIELD_INFO(tpt) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.tpt");
	}

	/**
	 * 成本总额
	 */
	DTO_FIELD(Float64, bct);
	DTO_FIELD_INFO(bct) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.bct");
	}

	/**
	 * 单位成本
	 */
	DTO_FIELD(Float64, uct);
	DTO_FIELD_INFO(uct) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.uct");
	}

	/**
	 * 商品利润
	 */
	DTO_FIELD(Float64, gpt);
	DTO_FIELD_INFO(gpt) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.gpt");
	}

	/**
	 * 商品利润率
	 */
	DTO_FIELD(String, gpr);
	DTO_FIELD_INFO(gpr) {
		info->description = ZH_WORDS_GETTER("sales_ranking_report.field.gpr");
	}
};


class SalesRankingReportPageDTO: public PageDTO<SalesRankingReportDTO::Wrapper>
{
	DTO_INIT(SalesRankingReportPageDTO,PageDTO<SalesRankingReportDTO::Wrapper>)
};


#include OATPP_CODEGEN_END(DTO)

#endif // _sales_ranking_report_TABLE_DTO_