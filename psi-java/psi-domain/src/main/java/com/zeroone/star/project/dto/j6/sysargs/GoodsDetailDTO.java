package com.zeroone.star.project.dto.j6.sysargs;

import io.swagger.annotations.ApiModel;
import io.swagger.annotations.ApiModelProperty;
import lombok.Data;

/**
 * <p>
 * 描述：商品详情对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Data
@ApiModel("商品详情数据对象")
public class GoodsDetailDTO extends GoodsAddDTO {
    @ApiModelProperty(value = "商品ID", example = "1")
    private String id;
    // 后面自己根据业务补充，我这演示就写这么多字段，大家在实现的时候要根据业务
}
