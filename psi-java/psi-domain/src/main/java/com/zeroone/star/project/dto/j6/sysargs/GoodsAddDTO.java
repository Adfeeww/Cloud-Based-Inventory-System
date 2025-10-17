package com.zeroone.star.project.dto.j6.sysargs;

import io.swagger.annotations.ApiModel;
import io.swagger.annotations.ApiModelProperty;
import lombok.Data;

/**
 * <p>
 * 描述：添加商品数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Data
@ApiModel("添加商品数据对象")
public class GoodsAddDTO {
    @ApiModelProperty(value = "商品名称", example = "小刀")
    private String name;
    @ApiModelProperty(value = "商品编号", example = "0001")
    private String number;
    @ApiModelProperty(value = "商品型号", example = "TDX_001")
    private String spec;
    @ApiModelProperty(value = "商品类别编号", example = "1")
    private String category;
    @ApiModelProperty(value = "商品品牌", example = "飞虎")
    private String brand;
    @ApiModelProperty(value = "商品图片", example = "小刀")
    private String picture;
    @ApiModelProperty(value = "商品图文描述", example = "小刀")
    private String pictureDescription;
    // 后面自己根据业务补充，我这演示就写这么多字段，大家在实现的时候要根据业务
}
