<!--
 * @Author: f1-duanhong 1271736670@qq.com
 * @Date: 2025-10-20 22:48:29
 * @LastEditors: f1-duanhong 1271736670@qq.com
 * @LastEditTime: 2025-10-20 22:56:19
 * @FilePath: \psi-frontend\src\views\sample\normalTable\Index.vue
 * @Description: 演示表格目录下通用表格组件NormalTable的使用
-->
<script lang="ts" setup>
import { ref } from 'vue'
import NormalTable from '@/components/normaltable/NormalTable.vue'

// 模拟获取供应商单据数据的接口
const getSupplierDocuments = (params: any) => {
  return new Promise((resolve) => {
    // 这里模拟接口返回数据，实际开发中替换为真实接口请求
    const mockData = {
      content: [
        {
          id: 1,
          belongOrg: '默认组织',
          supplier: '中创集团',
          documentTime: '2024-10-24',
          documentNo: 'CGDD2410241254104'
        },
        {
          id: 2,
          belongOrg: '默认组织',
          supplier: '依诺',
          documentTime: '2024-10-26',
          documentNo: 'CGDD2410261127201'
        },
        {
          id: 3,
          belongOrg: '默认组织',
          supplier: '塑料供应商',
          documentTime: '2024-10-26',
          documentNo: 'CGDD2410261321162'
        }
        // 可根据需要添加更多模拟数据
      ],
      pageable: {
        pageSize: params.size,
        pageNumber: params.page - 1
      },
      totalElements: 149 // 总条数，与图中一致
    }
    resolve(mockData)
  })
}

const normalTableRef = ref()
const tableParams = ref({})

const fetchData = () => {
  normalTableRef.value.getTableData()
}

const handleSelectChange = (selectedRows) => {
  console.log('选中的行数据：', selectedRows)
}
</script>

<template>
  <div class="supplier-document-page">
    <h1>供应商单据展示</h1>
    <el-button type="primary" @click="fetchData">刷新数据</el-button>
    <NormalTable
      ref="normalTableRef"
      :is-multiple-select="true"
      :is-show-index="true"
      :pageable="true"
      :params="tableParams"
      :api="getSupplierDocuments"
      @selectChange="handleSelectChange"
    >
      <el-table-column prop="belongOrg" label="所属组织" />
      <el-table-column prop="supplier" label="供应商" />
      <el-table-column prop="documentTime" label="单据时间">
        <template #default="scope">
          {{ scope.row.documentTime }}
        </template>
      </el-table-column>
      <el-table-column prop="documentNo" label="单据编号" />
    </NormalTable>
  </div>
</template>

<style scoped>
.supplier-document-page {
  padding: 20px;
}
</style>
