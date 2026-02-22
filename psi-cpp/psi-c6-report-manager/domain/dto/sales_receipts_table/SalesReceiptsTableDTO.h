#pragma once

#ifndef _SALESRECEIPTSTABLEDTO_
#define _SALESRECEIPTSTABLEDTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class SalesReceiptsTableDTO : public oatpp::DTO
{
	DTO_INIT(SalesReceiptsTableDTO, DTO);
	// 单据类型、所属组织、客户、单据时间、单据编号、单据金额、实际金额、单据收款、应收款余额、收款率、核销状态、备注信息
	API_DTO_FIELD_DEFAULT(String, type, ZH_WORDS_GETTER("sales_receipts_table.field.type"));
	API_DTO_FIELD_DEFAULT(String, frame, ZH_WORDS_GETTER("sales_receipts_table.field.frame"));
	API_DTO_FIELD_DEFAULT(String, customer, ZH_WORDS_GETTER("sales_receipts_table.field.customer"));
	API_DTO_FIELD_DEFAULT(String, time, ZH_WORDS_GETTER("sales_receipts_table.field.time"));
	API_DTO_FIELD_DEFAULT(String, number, ZH_WORDS_GETTER("sales_receipts_table.field.number"));
	API_DTO_FIELD_DEFAULT(Float64, total, ZH_WORDS_GETTER("sales_receipts_table.field.total"));
	API_DTO_FIELD_DEFAULT(Float64, actual, ZH_WORDS_GETTER("sales_receipts_table.field.actual"));
	API_DTO_FIELD_DEFAULT(Float64, money, ZH_WORDS_GETTER("sales_receipts_table.field.money"));
	API_DTO_FIELD_DEFAULT(Float64, balance, ZH_WORDS_GETTER("sales_receipts_table.field.balance"));
	API_DTO_FIELD_DEFAULT(Float64, rate, ZH_WORDS_GETTER("sales_receipts_table.field.rate"));
	API_DTO_FIELD_DEFAULT(String, nucleus, ZH_WORDS_GETTER("sales_receipts_table.field.nucleus"));
	API_DTO_FIELD_DEFAULT(String, data, ZH_WORDS_GETTER("sales_receipts_table.field.data"));
	};

/**
 * 示例分页传输对象
 */
class SalesReceiptsTablePageDTO : public PageDTO<SalesReceiptsTableDTO::Wrapper>
{
	DTO_INIT(SalesReceiptsTablePageDTO, PageDTO<SalesReceiptsTableDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_SALESRECEIPTSTABLEDTO_
