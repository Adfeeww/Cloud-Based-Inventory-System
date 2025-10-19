package com.zeroone.star.mail.controller;

import cn.hutool.core.bean.BeanUtil;
import com.zeroone.star.project.components.mail.MailComponent;
import com.zeroone.star.project.components.mail.MailMessage;
import com.zeroone.star.project.components.sms.aliyun.SmsComponent;
import com.zeroone.star.project.dto.mail.MailDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.mail.MailVO;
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
@Api(tags = "mail")
public class TestMailController {

    @Resource
    MailComponent mc;

    @PostMapping("/send")
    @ApiOperation(value = "发送邮件")
    public JsonVO<MailVO> testSend(MailDTO msg) {
        // 构建消息发送对象
        MailMessage mailMessage = new MailMessage();
        BeanUtil.copyProperties(msg, mailMessage);
        // 发送邮件
        MailMessage res = mc.sendMail(mailMessage);
        // 响应发送结果给前端
        MailVO mailVO = BeanUtil.toBean(res, MailVO.class);
        return JsonVO.success(mailVO);
    }
}

