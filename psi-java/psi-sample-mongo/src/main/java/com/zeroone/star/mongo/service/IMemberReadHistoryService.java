package com.zeroone.star.mongo.service;

import com.zeroone.star.project.dto.mongo.MemberReadHistoryDTO;
import com.zeroone.star.project.vo.mongo.MemberReadHistoryVO;

import java.util.List;

/**
 * <p>
 * 描述：会员浏览记录表 服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
public interface IMemberReadHistoryService {
    /**
     * 保存会员浏览记录
     * @param memberReadHistory 会员浏览记录
     * @return 影响行数
     */
    int save(MemberReadHistoryDTO memberReadHistory);

    /**
     * 删除会员浏览记录
     * @param ids 浏览记录编号
     * @return 影响行数
     */
    int remove(List<String> ids);

    /**
     * 查询会员浏览记录
     * @param memberId 会员编号
     * @return 会员浏览记录列表
     */
    List<MemberReadHistoryVO> list(Long memberId);
}
