package com.zeroone.star.sample.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j6.sysargs.GoodsAddDTO;
import com.zeroone.star.project.dto.j6.sysargs.GoodsDetailDTO;
import com.zeroone.star.project.dto.j6.sysargs.GoodsListDTO;
import com.zeroone.star.project.j6.sysargs.GoodsApis;
import com.zeroone.star.project.query.j6.sysargs.GoodsQuery;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiImplicitParam;
import io.swagger.annotations.ApiOperation;
import io.swagger.annotations.ApiParam;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * <p>
 * 描述：商品控制器类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@RestController
@RequestMapping("/goods")
@Api(tags = "商品管理")
public class GoodsController implements GoodsApis {

    @GetMapping
    @ApiOperation(value = "查询商品列表")
    @Override
    public JsonVO<PageDTO<GoodsListDTO>> listGoods(GoodsQuery query) {
        return null;
    }

    @GetMapping("/detail")
    @ApiOperation(value = "查询商品详情")
    @ApiImplicitParam(name = "id", value = "商品编号", required = true, example = "1d7b0520e93e72715d5d6af1fb7d9a37")
    @Override
    public JsonVO<GoodsDetailDTO> getGoodsDetail(String id) {
        return null;
    }

    @PostMapping
    @ApiOperation(value = "添加商品")
    @Override
    public JsonVO<String> addGoods(@RequestBody GoodsAddDTO goods) {
        return null;
    }

    @PutMapping
    @ApiOperation(value = "修改商品")
    @Override
    public JsonVO<String> updateGoods(@RequestBody GoodsDetailDTO goods) {
        return null;
    }

    @DeleteMapping
    @ApiOperation(value = "删除商品")
    @Override
    public JsonVO<List<String>> deleteGoods(
            @RequestBody
            @ApiParam(value = "删除编号列表", required = true, example = "[\"1d7b0520e93e72715d5d\", \"1d7b0520e93e72715d52\"]")
            List<String> ids) {
        return null;
    }
}
