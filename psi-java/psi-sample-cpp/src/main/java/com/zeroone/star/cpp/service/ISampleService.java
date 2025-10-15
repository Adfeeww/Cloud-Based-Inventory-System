package com.zeroone.star.cpp.service;

import com.zeroone.star.cpp.config.FeignConfiguration;
import com.zeroone.star.cpp.factory.CppServiceFallBack;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.sample.SampleAddDTO;
import com.zeroone.star.project.dto.sample.SampleDTO;
import com.zeroone.star.project.query.sample.SampleQuery;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.cloud.openfeign.FeignClient;
import org.springframework.web.bind.annotation.*;

import java.util.List;
import java.util.Map;

/**
 * <p>
 * 演示示例表 服务类
 * </p>
 * @author awei
 * @since 2025-10-12
 */
@FeignClient(
        name = "${cpp.sample.name}",
        url = "${cpp.sample.url}",
        fallbackFactory = CppServiceFallBack.class,
        configuration = FeignConfiguration.class
)
public interface ISampleService {
    /**
     * 获取所有数据
     * @param query 查询参数
     * @return 所有数据
     */
    @GetMapping("/sample")
    JsonVO<PageDTO<SampleDTO>> listAll(@RequestParam Map<String, Object> query);

    /**
     * 新增数据
     * @param dto 新增参数
     * @return 新增结果
     */
    @PostMapping("/sample")
    JsonVO<String> add(@RequestBody SampleAddDTO dto);

    /**
     * 修改数据
     * @param dto 修改参数
     * @return 修改结果
     */
    @PutMapping("/sample")
    JsonVO<String> modify(@RequestBody SampleDTO dto);

    /**
     * 删除数据
     * @param ids 删除参数
     * @return 删除结果
     */
    @DeleteMapping("/sample")
    JsonVO<List<String>> remove(@RequestBody List<String> ids);
}
