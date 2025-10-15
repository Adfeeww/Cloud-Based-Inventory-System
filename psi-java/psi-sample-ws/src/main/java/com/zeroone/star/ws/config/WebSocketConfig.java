package com.zeroone.star.ws.config;

import cn.hutool.json.JSONObject;
import com.zeroone.star.project.components.jwt.JwtComponent;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.ComponentScan;
import org.springframework.context.annotation.Configuration;
import org.springframework.web.socket.config.annotation.EnableWebSocket;
import org.springframework.web.socket.server.standard.ServerEndpointExporter;

import javax.websocket.HandshakeResponse;
import javax.websocket.server.HandshakeRequest;
import javax.websocket.server.ServerEndpointConfig;
import java.util.List;

/**
 * <p>
 * 描述：Websocket配置类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Configuration
@ComponentScan({
        "com.zeroone.star.project.components.jwt"
})
@EnableWebSocket
public class WebSocketConfig extends ServerEndpointConfig.Configurator {

    @Bean
    public ServerEndpointExporter serverEndpoint() {
        return new ServerEndpointExporter();
    }

    @Override
    public void modifyHandshake(ServerEndpointConfig sec, HandshakeRequest request, HandshakeResponse response) {
        List<String> secs = request.getHeaders().get("Sec-WebSocket-Protocol");
        response.getHeaders().put("Sec-WebSocket-Protocol", secs);
        //获取Jwt组件
        JwtComponent jwt = SpringContextHolder.getBean(JwtComponent.class);
        //解析凭证
        String token = secs.get(0);
        try {
            JSONObject jobj = new JSONObject(jwt.defaultRsaVerify(token));
            // 获取当前用户id
            sec.getUserProperties().put("uid", jobj.get("id").toString());
        } catch (Exception e) {
            throw new RuntimeException(e);
        }
        super.modifyHandshake(sec, request, response);
    }
}
