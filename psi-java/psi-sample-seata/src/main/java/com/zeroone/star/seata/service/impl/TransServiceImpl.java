package com.zeroone.star.seata.service.impl;

import com.zeroone.star.seata.service.ITransService;
import io.seata.spring.annotation.GlobalTransactional;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.stereotype.Service;

import javax.annotation.Resource;
import java.util.Random;

/**
 * <p>
 * 描述：测试服务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Service
@GlobalTransactional
public class TransServiceImpl implements ITransService {

    private final Random random = new Random();

    @Resource
    JdbcTemplate jdbc;

    @Override
    public int saveData() {
        if (random.nextBoolean()){
            String sql = "UPDATE `sample` SET `name` = '李华' WHERE `id` = '05fff26fea3146a91f4dad222a8930b0'";
            return jdbc.update(sql);
        }
        return 0;
    }
}
