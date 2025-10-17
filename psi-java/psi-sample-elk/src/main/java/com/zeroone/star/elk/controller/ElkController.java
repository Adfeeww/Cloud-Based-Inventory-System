package com.zeroone.star.elk.controller;

import io.swagger.annotations.Api;
import io.swagger.annotations.ApiOperation;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 演示示例表 前端控制器
 * </p>
 * @author awei
 * @since 2025-10-12
 */
@RestController
@Api(tags = "elk")
public class ElkController {
    @GetMapping("/get")
    @ApiOperation(value = "测试访问")
    public String testGet() {
        return "hello elk";
    }
}

