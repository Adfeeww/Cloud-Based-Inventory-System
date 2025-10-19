package com.zeroone.star.pdf.controller;

import cn.hutool.core.date.DateTime;
import com.zeroone.star.project.components.pdf.PdfComponent;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiOperation;
import lombok.SneakyThrows;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestMapping;

import javax.annotation.Resource;
import java.io.ByteArrayOutputStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Map;

/**
 * <p>
 * 演示示例表 前端控制器
 * </p>
 * @author awei
 * @since 2025-10-12
 */
@Controller
@RequestMapping("/export")
@Api(tags = "pdf")
public class TestPdfController {

    @Resource
    PdfComponent pdf;

    @SneakyThrows
    @GetMapping(value = "normal-pdf", produces = "application/pdf")
    @ApiOperation(value = "导出普通报表")
    public ResponseEntity<byte[]> testExport1() {
        // 设置模板数据
        Map<String, Object> datas = new HashMap<>(2);
        datas.put("str", "张三");
        ArrayList<String> list = new ArrayList<>();
        list.add("王麻子");
        list.add("李麻子");
        list.add("韩老魔");
        datas.put("list", list);
        // 导出到pdf
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        pdf.generateToStream("template.fo", datas, out);
        byte[] bytes = out.toByteArray();
        out.close();
        // 响应文件给前端
        HttpHeaders headers = new HttpHeaders();
        String filename = "rep-" + DateTime.now().toString("yyyyMMddHHmmssS") + ".pdf";
        headers.setContentDispositionFormData("attachment", filename);
        headers.setContentType(MediaType.APPLICATION_PDF);
        return new ResponseEntity<>(bytes, headers, HttpStatus.CREATED);
    }

    @SneakyThrows
    @GetMapping(value = "barcode-pdf", produces = "application/pdf")
    @ApiOperation(value = "导出码报表")
    public ResponseEntity<byte[]> testExport2() {
        // 设置模板数据
        Map<String, Object> datas = new HashMap<>(2);
        datas.put("url", "https://www.baidu.com");
        datas.put("keywords", "百度一下");
        datas.put("barcode", "111222333");
        // 导出到pdf
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        pdf.generateToStream("barcode.fo", datas, out);
        byte[] bytes = out.toByteArray();
        out.close();
        // 响应文件给前端
        HttpHeaders headers = new HttpHeaders();
        String filename = "rep-" + DateTime.now().toString("yyyyMMddHHmmssS") + ".pdf";
        headers.setContentDispositionFormData("attachment", filename);
        headers.setContentType(MediaType.APPLICATION_PDF);
        return new ResponseEntity<>(bytes, headers, HttpStatus.CREATED);
    }
}

