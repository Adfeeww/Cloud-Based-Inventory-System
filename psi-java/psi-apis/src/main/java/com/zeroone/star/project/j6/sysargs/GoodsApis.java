package com.zeroone.star.project.j6.sysargs;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j6.sysargs.GoodsAddDTO;
import com.zeroone.star.project.dto.j6.sysargs.GoodsDetailDTO;
import com.zeroone.star.project.dto.j6.sysargs.GoodsListDTO;
import com.zeroone.star.project.query.j6.sysargs.GoodsQuery;
import com.zeroone.star.project.vo.JsonVO;

import java.util.List;

/**
 * <p>
 * 描述：商品管理接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
public interface GoodsApis {
    /**
     * 查询商品列表
     * @param query 查询参数
     * @return 商品列表
     */
    JsonVO<PageDTO<GoodsListDTO>> listGoods(GoodsQuery query);

    /**
     * 查询商品详情
     * @param id 商品ID
     * @return 商品详情
     */
    JsonVO<GoodsDetailDTO> getGoodsDetail(String id);

    /**
     * 添加商品
     * @param goods 商品添加数据对象
     * @return 添加结果
     */
    JsonVO<String> addGoods(GoodsAddDTO goods);

    /**
     * 修改商品
     * @param goods 商品修改数据对象
     * @return 修改结果
     */
    JsonVO<String> updateGoods(GoodsDetailDTO goods);

    /**
     * 删除商品
     * @param ids 删除商品ID列表
     * @return 删除结果
     */
    JsonVO<List<String>> deleteGoods(List<String> ids);

    // 后面自己根据业务补充，我这演示就写这么多字段，大家在实现的时候要根据业务
}
