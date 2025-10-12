package com.zeroone.star.sample.service.impl;

import com.zeroone.star.project.dto.sample.SampleAddDTO;
import com.zeroone.star.project.dto.sample.SampleDTO;
import com.zeroone.star.sample.entity.Sample;
import org.mapstruct.Mapper;

/**
 * <p>
 * 描述：Sample对应MapStruct映射接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Mapper(componentModel = "spring")
public interface MsSampleMapper {
    /**
     * 映射DTO
     * @param entity 实体
     * @return DTO
     */
    SampleDTO sampleToSampleDto(Sample entity);

    /**
     * 映射实体
     * @param dto SampleAddDTO
     * @return 实体
     */
    Sample addDtoToSample(SampleAddDTO dto);

    /**
     * 映射实体
     * @param dto SampleDTO
     * @return 实体
     */
    Sample sampleDtoToSample(SampleDTO dto);
}
