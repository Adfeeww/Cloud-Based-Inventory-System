#pragma once

#ifndef _SUPPLIERSTATEMENTDTO_
#define _SUPPLIERSTATEMENTDTO_

#include "../../GlobalInclude.h"
#include "tree/TreeNode.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 明细
 */
class SupplierStatementDetailDTO : public oatpp::DTO
{
	DTO_INIT(SupplierStatementDetailDTO, DTO);
	// 名称、属性、单位、单价、数量、折扣额、金额、税额、价税合计
	API_DTO_FIELD_DEFAULT(String, name, ZH_WORDS_GETTER("supplier_statement.detail.name"));
	API_DTO_FIELD_DEFAULT(String, attr, ZH_WORDS_GETTER("supplier_statement.detail.attr"));
	API_DTO_FIELD_DEFAULT(String, unit, ZH_WORDS_GETTER("supplier_statement.detail.unit"));
	API_DTO_FIELD_DEFAULT(Float64, price, ZH_WORDS_GETTER("supplier_statement.detail.price"));
	API_DTO_FIELD_DEFAULT(Int32, nums, ZH_WORDS_GETTER("supplier_statement.detail.nums"));
	API_DTO_FIELD_DEFAULT(Float64, dsc, ZH_WORDS_GETTER("supplier_statement.detail.dsc"));
	API_DTO_FIELD_DEFAULT(Float64, total, ZH_WORDS_GETTER("supplier_statement.detail.total"));
	API_DTO_FIELD_DEFAULT(Float64, tat, ZH_WORDS_GETTER("supplier_statement.detail.tat"));
	API_DTO_FIELD_DEFAULT(Float64, tpt, ZH_WORDS_GETTER("supplier_statement.detail.tpt"));
};
/**
 * 单据
 */
class SupplierStatementItemDTO : public oatpp::DTO
{
	DTO_INIT(SupplierStatementItemDTO, DTO);
	// 单据类型、所属组织、单据时间、单据编号、单据金额、优惠金额、应付金额、实付金额、应付款余额、备注
	// 期初余额空指针写入文件报错
	//API_DTO_FIELD(String, bill, ZH_WORDS_GETTER("supplier_statement.statement.bill"), false, "");
	//API_DTO_FIELD(String, frame, ZH_WORDS_GETTER("supplier_statement.statement.frame"), false, "");
	//API_DTO_FIELD(String, time, ZH_WORDS_GETTER("supplier_statement.statement.time"), false, "");
	//API_DTO_FIELD(String, number, ZH_WORDS_GETTER("supplier_statement.statement.number"), false, "");
	//API_DTO_FIELD(Float64, total, ZH_WORDS_GETTER("supplier_statement.statement.total"), false, 0.0);
	//API_DTO_FIELD(Float64, discount, ZH_WORDS_GETTER("supplier_statement.statement.discount"), false, 0.0);
	//API_DTO_FIELD(Float64, actual, ZH_WORDS_GETTER("supplier_statement.statement.actual"), false, 0.0);
	//API_DTO_FIELD(Float64, money, ZH_WORDS_GETTER("supplier_statement.statement.money"), false, 0.0);
	//API_DTO_FIELD(Float64, balance, ZH_WORDS_GETTER("supplier_statement.statement.balance"), false, 0.0);
	//API_DTO_FIELD(String, data, ZH_WORDS_GETTER("supplier_statement.statement.data"), false, "");
	//API_DTO_FIELD(List<SupplierStatementDetailDTO::Wrapper>, details, ZH_WORDS_GETTER("supplier_statement.detail.summary"), false, {});
	// 加了默认值期初余额其他部分也一长串0
	// 显示明细时用自增col不能正确定位期初余额，干脆另外用具体的col定位
	API_DTO_FIELD_DEFAULT(String, bill, ZH_WORDS_GETTER("supplier_statement.statement.bill"));
	API_DTO_FIELD_DEFAULT(String, frame, ZH_WORDS_GETTER("supplier_statement.statement.frame"));
	API_DTO_FIELD_DEFAULT(String, time, ZH_WORDS_GETTER("supplier_statement.statement.time"));
	API_DTO_FIELD_DEFAULT(String, number, ZH_WORDS_GETTER("supplier_statement.statement.number"));
	API_DTO_FIELD_DEFAULT(Float64, total, ZH_WORDS_GETTER("supplier_statement.statement.total"));
	API_DTO_FIELD_DEFAULT(Float64, discount, ZH_WORDS_GETTER("supplier_statement.statement.discount"));
	API_DTO_FIELD_DEFAULT(Float64, actual, ZH_WORDS_GETTER("supplier_statement.statement.actual"));
	API_DTO_FIELD_DEFAULT(Float64, money, ZH_WORDS_GETTER("supplier_statement.statement.money"));
	API_DTO_FIELD_DEFAULT(Float64, balance, ZH_WORDS_GETTER("supplier_statement.statement.balance"));
	API_DTO_FIELD_DEFAULT(String, data, ZH_WORDS_GETTER("supplier_statement.statement.data"));
	API_DTO_FIELD(List<SupplierStatementDetailDTO::Wrapper>, details, ZH_WORDS_GETTER("supplier_statement.detail.summary"), false, {});
//public:
//	void addDetail(shared_ptr<TreeNode> detail) override
//	{
//		details->push_back(Wrapper(dynamic_pointer_cast<SupplierStatementDetailDTO>(detail), Wrapper::Class::getType()));
//	}
};
/**
 * 整体
 */
class SupplierStatementDTO : public oatpp::DTO
{
	DTO_INIT(SupplierStatementDTO, DTO);
	API_DTO_FIELD(List<SupplierStatementItemDTO::Wrapper>, nodes, ZH_WORDS_GETTER("supplier_statement.statement.summary"), false, {});
//public:
//	void addDetail(shared_ptr<TreeNode> node) override
//	{
//		nodes->push_back(Wrapper(dynamic_pointer_cast<SupplierStatementItemDTO>(node), Wrapper::Class::getType()));
//	}
};

/**
 * 整体-分页
 */
class SupplierStatementPageDTO : public PageDTO<SupplierStatementItemDTO::Wrapper>
{
	DTO_INIT(SupplierStatementPageDTO, PageDTO<SupplierStatementItemDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_SUPPLIERSTATEMENTDTO_
