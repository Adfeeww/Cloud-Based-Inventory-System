package com.zeroone.star.cpp.controller;

import cn.hutool.core.bean.BeanUtil;
import com.zeroone.star.cpp.service.ISampleService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.sample.SampleAddDTO;
import com.zeroone.star.project.dto.sample.SampleDTO;
import com.zeroone.star.project.query.sample.SampleQuery;
import com.zeroone.star.project.sample.SampleApis;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiImplicitParam;
import io.swagger.annotations.ApiOperation;
import io.swagger.annotations.ApiParam;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;

import javax.annotation.Resource;
import java.util.List;

/**
 * <p>
 * 演示示例表 前端控制器
 * </p>
 * @author awei
 * @since 2025-10-12
 */
@RestController
@RequestMapping("/cpp")
@Api(tags = "cpp")
public class SampleController implements SampleApis {

    @Resource
    ISampleService service;

    @PostMapping("/add-sample")
    @ApiOperation(value = "添加数据")
    @Override
    public JsonVO<String> addSample(@RequestBody SampleAddDTO addDto) {
        return service.add(addDto);
    }

    @PutMapping("/modify-sample")
    @ApiOperation(value = "修改数据")
    @Override
    public JsonVO<String> modifySample(@RequestBody SampleDTO dto) {
        return service.modify(dto);
    }

    @GetMapping("/query")
    @ApiOperation(value = "查询所有数据")
    @Override
    public JsonVO<PageDTO<SampleDTO>> queryAll(@Validated SampleQuery condition) {
        return service.listAll(BeanUtil.beanToMap(condition, false, true));
    }

    @GetMapping("/query-one")
    @ApiOperation(value = "查询单个数据")
    @ApiImplicitParam(name = "id", value = "编号", required = true, example = "1d7b0520e93e72715d5d6af1fb7d9a37")
    @Override
    public JsonVO<SampleDTO> queryById(String id) {
        return null;
    }

    @DeleteMapping("/remove-sample")
    @ApiOperation(value = "删除数据")
    @Override
    public JsonVO<List<String>> removeSample(
            @ApiParam(value = "编号列表", required = true, example = "[\"1\", \"2\"]")
            @RequestBody List<String> ids) {
        return service.remove(ids);
    }
}

