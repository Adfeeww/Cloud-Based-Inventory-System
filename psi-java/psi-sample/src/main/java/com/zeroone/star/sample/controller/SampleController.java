package com.zeroone.star.sample.controller;


import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.sample.SampleAddDTO;
import com.zeroone.star.project.dto.sample.SampleDTO;
import com.zeroone.star.project.query.sample.SampleQuery;
import com.zeroone.star.project.sample.SampleApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.sample.entity.Sample;
import com.zeroone.star.sample.service.ISampleService;
import com.zeroone.star.sample.service.impl.MsSampleMapper;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiImplicitParam;
import io.swagger.annotations.ApiOperation;
import io.swagger.annotations.ApiParam;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
import springfox.documentation.spring.web.json.Json;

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
@RequestMapping("/sample")
@Api(tags = "sample")
@Validated
public class SampleController implements SampleApis {

    @Resource
    ISampleService service;

    @Resource
    MsSampleMapper ms;

    @PostMapping("/add-sample")
    @ApiOperation(value = "添加数据")
    @Override
    public JsonVO<String> addSample(@Validated @RequestBody SampleAddDTO addDto) {
        Sample sample = ms.addDtoToSample(addDto);
        if (service.save(sample)) {
            return JsonVO.success(sample.getId());
        }
        return JsonVO.fail(null);
    }

    @PutMapping("/modify-sample")
    @ApiOperation(value = "修改数据")
    @Override
    public JsonVO<String> modifySample(@Validated @RequestBody SampleDTO dto) {
        if (service.updateById(ms.sampleDtoToSample(dto))) {
            return JsonVO.success(dto.getId());
        }
        return JsonVO.fail(null);
    }

    @GetMapping("/query-all")
    @ApiOperation(value = "查询所有数据")
    @Override
    public JsonVO<PageDTO<SampleDTO>> queryAll(@Validated SampleQuery condition) {
        return JsonVO.success(service.listAll(condition));
    }

    @GetMapping("/query-one")
    @ApiOperation(value = "查询单个数据")
    @ApiImplicitParam(name = "id", value = "编号", required = true, example = "1d7b0520e93e72715d5d6af1fb7d9a37")
    @Override
    public JsonVO<SampleDTO> queryById(String id) {
        return JsonVO.success(service.getById(id));
    }

    @DeleteMapping("/remove-sample")
    @ApiOperation(value = "删除数据")
    @Override
    public JsonVO<List<String>> removeSample(
            @ApiParam(value = "编号列表", required = true, example = "[\"1\", \"2\"]")
            @RequestBody List<String> ids) {
        if (service.removeByIds(ids)) {
            return JsonVO.success(ids);
        }
        return JsonVO.fail(null);
    }

    @GetMapping("/test-seata")
    @ApiOperation(value = "测试Seata")
    public JsonVO<String> testSeata() {
        try {
            service.testSeata();
            return JsonVO.success("数据保存成功");
        } catch (Exception e) {
            return JsonVO.fail(e.getMessage());
        }
    }
}

