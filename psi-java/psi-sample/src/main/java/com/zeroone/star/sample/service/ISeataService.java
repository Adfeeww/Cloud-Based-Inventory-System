package com.zeroone.star.sample.service;

import org.springframework.cloud.openfeign.FeignClient;
import org.springframework.web.bind.annotation.PutMapping;

/**
 * <p>
 * 描述：声明式服务调用seata模块
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@FeignClient(name = "${sn.seata}")
public interface ISeataService {

    /**
     * 测试保存数据
     * @return 保存成功返回1
     */
    @PutMapping("/modify")
    Integer testSave();
}
