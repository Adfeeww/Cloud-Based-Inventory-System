package com.zeroone.star.seata.controller;

import com.zeroone.star.seata.service.ITransService;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiOperation;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RestController;

import javax.annotation.Resource;

/**
 * <p>
 * 演示示例表 前端控制器
 * </p>
 * @author awei
 * @since 2025-10-12
 */
@RestController
@Api(tags = "seata")
public class SeataController {

    @Resource
    ITransService service;

    @PutMapping("/modify")
    @ApiOperation(value = "测试修改")
    public Integer testSend() {
        int i = service.saveData();
        System.out.println("修改结果：" + i);
        return i;
    }
}

