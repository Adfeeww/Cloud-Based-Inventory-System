package com.zeroone.star.mongo.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.zeroone.star.mongo.entity.MemberReadHistory;
import com.zeroone.star.mongo.mapper.MemberReadHistoryRepository;
import com.zeroone.star.mongo.service.IMemberReadHistoryService;
import com.zeroone.star.project.dto.mongo.MemberReadHistoryDTO;
import com.zeroone.star.project.vo.mongo.MemberReadHistoryVO;
import org.springframework.stereotype.Service;

import javax.annotation.Resource;
import java.util.ArrayList;
import java.util.Date;
import java.util.List;

/**
 * <p>
 * 描述：会员浏览记录表 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Service
public class MemberReadHistoryServiceImpl implements IMemberReadHistoryService {

    @Resource
    MemberReadHistoryRepository repository;

    @Override
    public int save(MemberReadHistoryDTO memberReadHistory) {
        MemberReadHistory history = new MemberReadHistory();
        BeanUtil.copyProperties(memberReadHistory, history);
        history.setCreateTime(new Date());
        repository.save(history);
        return 1;
    }

    @Override
    public int remove(List<String> ids) {
        ArrayList<MemberReadHistory> deletes = new ArrayList<>();
        for (String id : ids) {
            MemberReadHistory history = new MemberReadHistory();
            history.setId(id);
            deletes.add(history);
        }
        repository.deleteAll(deletes);
        return ids.size();
    }

    @Override
    public List<MemberReadHistoryVO> list(Long memberId) {
        List<MemberReadHistory> res = repository.findByMemberIdOrderByCreateTimeDesc(memberId);
        ArrayList<MemberReadHistoryVO> vos = new ArrayList<>();
        for (MemberReadHistory history : res) {
            MemberReadHistoryVO vo = new MemberReadHistoryVO();
            BeanUtil.copyProperties(history, vo, true);
            vos.add(vo);
        }
        return vos;
    }
}
