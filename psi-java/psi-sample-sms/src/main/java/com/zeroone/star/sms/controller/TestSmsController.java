package com.zeroone.star.sms.controller;

import com.zeroone.star.project.components.sms.aliyun.SmsComponent;
import com.zeroone.star.project.components.sms.aliyun.SmsResult;
import com.zeroone.star.project.dto.notify.SampleNotifyDTO;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.annotations.Api;
import io.swagger.annotations.ApiOperation;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RestController;

import javax.annotation.Resource;
import java.util.HashMap;
import java.util.Random;

/**
 * <p>
 * 演示示例表 前端控制器
 * </p>
 * @author awei
 * @since 2025-10-12
 */
@RestController
@Api(tags = "rmq")
public class TestSmsController {

    @Resource
    SmsComponent sms;

    @PostMapping("/send")
    @ApiOperation(value = "发送短信")
    public JsonVO<String> testSend(String phone) {
        // 测试参数
        HashMap<String, String> params = new HashMap<>();
        params.put("code", new Random().nextInt(999999) + "");
        SmsResult smsResult = sms.sendSms(phone, "阿里云短信测试", "SMS_154950909", params);
        if ("OK".equalsIgnoreCase(smsResult.getCode())){
            return JsonVO.success(smsResult.toString());
        }
        return JsonVO.fail(smsResult.toString());
    }
}

