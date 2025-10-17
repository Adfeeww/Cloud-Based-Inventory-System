package com.zeroone.star.mongo.controller;

import com.zeroone.star.mongo.service.IMemberReadHistoryService;
import com.zeroone.star.project.dto.mongo.MemberReadHistoryDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.mongo.MemberReadHistoryVO;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiOperation;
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
@Api(tags = "mongo")
public class MongoController {

    @Resource
    IMemberReadHistoryService service;

    @PostMapping("/create")
    @ApiOperation(value = "创建会员浏览记录")
    public JsonVO<Integer> create(MemberReadHistoryDTO history) {
        return JsonVO.success(service.save(history));
    }

    @DeleteMapping("/delete")
    @ApiOperation(value = "删除会员浏览记录")
    public JsonVO<Integer> delete(@RequestParam("ids") List<String> ids) {
        return JsonVO.success(service.remove(ids));
    }

    @GetMapping("/list")
    @ApiOperation(value = "查询会员浏览记录")
    public JsonVO<List<MemberReadHistoryVO>> list(Long memberId) {
        return JsonVO.success(service.list(memberId));
    }
}

