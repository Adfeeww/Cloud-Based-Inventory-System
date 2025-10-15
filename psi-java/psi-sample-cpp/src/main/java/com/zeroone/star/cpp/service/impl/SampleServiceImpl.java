package com.zeroone.star.cpp.service.impl;

import com.zeroone.star.cpp.service.ISampleService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.sample.SampleAddDTO;
import com.zeroone.star.project.dto.sample.SampleDTO;
import com.zeroone.star.project.vo.JsonVO;
import lombok.AllArgsConstructor;
import org.springframework.stereotype.Service;

import java.util.List;
import java.util.Map;

/**
 * <p>
 * 演示示例表 服务实现类
 * </p>
 * @author awei
 * @since 2025-10-12
 */
@AllArgsConstructor
public class SampleServiceImpl implements ISampleService {

    private final Throwable throwable;

    private <T> JsonVO<T> setMessage(JsonVO<T> vo) {
        if (throwable.getMessage() != null) {
            vo.setMessage(throwable.getMessage());
        } else {
            vo.setMessage(throwable.getClass().toGenericString());
        }
        return vo;
    }

    @Override
    public JsonVO<PageDTO<SampleDTO>> listAll(Map<String, Object> query) {
        return setMessage(JsonVO.fail(null));
    }

    @Override
    public JsonVO<String> add(SampleAddDTO dto) {
        return setMessage(JsonVO.fail(null));
    }

    @Override
    public JsonVO<String> modify(SampleDTO dto) {
        return setMessage(JsonVO.fail(null));
    }

    @Override
    public JsonVO<List<String>> remove(List<String> ids) {
        return setMessage(JsonVO.fail(null));
    }
}
