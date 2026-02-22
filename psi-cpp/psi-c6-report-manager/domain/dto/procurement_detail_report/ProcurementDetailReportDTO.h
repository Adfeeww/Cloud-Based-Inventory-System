#pragma once
#ifndef _SAMPLE_DTO1_
#define _SAMPLE_DTO1_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


/*
销售明细表数据传输对象
*/
class ProcurementDetailReportDTO : public oatpp::DTO
{
	DTO_INIT(ProcurementDetailReportDTO, DTO);

	/*
		DTO_FIELD_INFO(sex) {
		info->description = ZH_WORDS_GETTER("sample.field.sex");
	}
	*/
	//编号
	DTO_FIELD(String, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.id");
	}

	//单据类型
	DTO_FIELD(String, billType);
	DTO_FIELD_INFO(billType) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.bill_type");
	}
	//所属组织
	DTO_FIELD(String, frame);
	DTO_FIELD_INFO(frame) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.frame");
	}
	//客户
	DTO_FIELD(String, customer);
	DTO_FIELD_INFO(customer) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.customer");
	}
	//单据时间
	DTO_FIELD(String, time);
	DTO_FIELD_INFO(time) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.time");
	}
	//单据编号
	DTO_FIELD(String, number);
	DTO_FIELD_INFO(number) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.number");
	}
	//商品名称
	DTO_FIELD(String, goods);
	DTO_FIELD_INFO(goods) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.goods");
	}
	//辅助属性
	DTO_FIELD(String, attr);
	DTO_FIELD_INFO(attr) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.attr");
	}
	//仓库
	DTO_FIELD(String, warehouse);
	DTO_FIELD_INFO(warehouse) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.warehouse");
	}
	//单位(个)
	DTO_FIELD(String, unit);
	DTO_FIELD_INFO(unit) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.unit");
	}
	//单价
	DTO_FIELD(Float64, price);
	DTO_FIELD_INFO(price) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.price");
	}
	//数量
	DTO_FIELD(Float64, nums);
	DTO_FIELD_INFO(nums) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.nums");
	}
	//折扣额
	DTO_FIELD(Float64, dsc);
	DTO_FIELD_INFO(dsc) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.dsc");
	}
	//金额
	DTO_FIELD(Float64, total);
	DTO_FIELD_INFO(total) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.total");
	}
	//税额
	DTO_FIELD(Float64, tat);
	DTO_FIELD_INFO(tat) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.tat");
	}
	//价额统计
	DTO_FIELD(Float64, tpt);
	DTO_FIELD_INFO(tpt) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.tpt");
	}
	//备注信息
	DTO_FIELD(String, datas);
	DTO_FIELD_INFO(datas) {
		info->description = ZH_WORDS_GETTER("sales_detail_repory.field.data");
	}
};

/*
* 分页销售明细表传输对象
*/
class ProcurementDetailReportPageDTO : public PageDTO<ProcurementDetailReportDTO::Wrapper>
{
	DTO_INIT(ProcurementDetailReportPageDTO, PageDTO<ProcurementDetailReportDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif //_SAMPLE_DTO_