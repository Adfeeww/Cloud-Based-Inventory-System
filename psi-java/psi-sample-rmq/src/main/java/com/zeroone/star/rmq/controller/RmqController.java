package com.zeroone.star.rmq.controller;

import com.zeroone.star.project.dto.notify.SampleNotifyDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.rmq.comp.RpMsgComponent;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiOperation;
import org.springframework.web.bind.annotation.PostMapping;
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
@Api(tags = "rmq")
public class RmqController {

    @Resource
    RpMsgComponent rp;

    @PostMapping("/send")
    @ApiOperation(value = "发送消息")
    public JsonVO<String> testSend(SampleNotifyDTO dto) {
        rp.publish(dto);
        return JsonVO.success("发送成功");
    }
}

