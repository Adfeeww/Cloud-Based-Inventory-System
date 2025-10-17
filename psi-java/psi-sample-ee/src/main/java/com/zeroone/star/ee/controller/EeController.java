package com.zeroone.star.ee.controller;

import cn.easyes.core.conditions.LambdaEsQueryWrapper;
import com.zeroone.star.ee.entity.Document;
import com.zeroone.star.ee.mapper.DocumentMapper;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiOperation;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RestController;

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
@Api(tags = "ee")
public class EeController {

    @Resource
    DocumentMapper mapper;

    @PostMapping("/insert")
    @ApiOperation(value = "插入数据")
    public Integer insert(String title, String content) {
        Document document = new Document();
        document.setTitle(title);
        document.setContent(content);
        return mapper.insert(document);
    }

    @GetMapping("/search")
    @ApiOperation(value = "查询数据")
    public List<Document> search(String title){
        LambdaEsQueryWrapper<Document> wrapper = new LambdaEsQueryWrapper<>();
        wrapper.like(Document::getTitle, title);
        return mapper.selectList(wrapper);
    }
}

