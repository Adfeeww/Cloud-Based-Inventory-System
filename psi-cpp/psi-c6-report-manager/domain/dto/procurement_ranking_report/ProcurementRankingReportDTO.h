#ifndef _PROCUREMENT_RANKING_REPORT_
#define _PROCUREMENT_RANKING_REPORT_
#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 采购排行报表数据传输对象
 * 用于前端API接口数据传输，包含商品基础信息和采购统计数据
 * 采用按需映射设计，只包含前端展示所需的核心字段
 */
class ProcurementRankingDTO : public oatpp::DTO
{
	DTO_INIT(ProcurementRankingDTO, DTO);

    // ==================== 商品基础信息 ====================
    // 来自goods表，用于商品识别和展示
    API_DTO_FIELD_DEFAULT(String, name, ZH_WORDS_GETTER("procurement_ranking.field.name"));         // 商品名称
    API_DTO_FIELD_DEFAULT(String, number, ZH_WORDS_GETTER("procurement_ranking.field.number"));     // 商品编号
    API_DTO_FIELD_DEFAULT(String, spec, ZH_WORDS_GETTER("procurement_ranking.field.spec"));         // 规格型号

    // ==================== 采购排行统计字段 ====================
    // 来自bor_info表和SQL计算结果，用于排行展示和分析
    API_DTO_FIELD_DEFAULT(String, attr, ZH_WORDS_GETTER("procurement_ranking.field.attr"));         // 辅助属性（如颜色、尺寸等）
    API_DTO_FIELD_DEFAULT(String, unit, ZH_WORDS_GETTER("procurement_ranking.field.unit"));         // 计量单位
    API_DTO_FIELD_DEFAULT(Int64, nums, ZH_WORDS_GETTER("procurement_ranking.field.nums"));         // 采购总数量
    API_DTO_FIELD_DEFAULT(Int64, dsc, ZH_WORDS_GETTER("procurement_ranking.field.dsc"));           // 总折扣额
    API_DTO_FIELD_DEFAULT(Float32, tat, ZH_WORDS_GETTER("procurement_ranking.field.tat"));         // 总税额
    API_DTO_FIELD_DEFAULT(Float32, tpt, ZH_WORDS_GETTER("procurement_ranking.field.tpt"));         // 价税合计（含税总金额）
    API_DTO_FIELD_DEFAULT(Float32, bct, ZH_WORDS_GETTER("procurement_ranking.field.bct"));         // 总成本（采购成本总和）
    API_DTO_FIELD_DEFAULT(Float32, uct, ZH_WORDS_GETTER("procurement_ranking.field.uct"));         // 单位成本（平均成本）

};

/**
 * 采购排行报表分页查询响应对象
 * 继承自PageDTO，包含分页信息和ProcurementRankingDTO数据列表
 * 用于前端分页展示采购排行数据
 */
class ProcurementRankingPageDTO :public PageDTO<ProcurementRankingDTO::Wrapper>
{
    DTO_INIT(ProcurementRankingPageDTO, PageDTO<ProcurementRankingDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif