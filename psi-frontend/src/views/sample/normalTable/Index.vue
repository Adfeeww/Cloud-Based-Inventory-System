<template>
  <div class="supplier-document-page">
    <div class="page-header">
      <h1>供应商单据展示</h1>
      <el-button type="primary" @click="fetchData">刷新数据</el-button>
    </div>

    <NormalTable
      ref="normalTableRef"
      :params="tableParams"
      :api="getSupplierDocuments"
      :tabdatacolumns="tableColumns"
    >
      <el-table-column prop="belongOrg" label="所属组织" min-width="120" />
      <el-table-column prop="supplier" label="供应商" min-width="120" />
      <el-table-column prop="documentTime" label="单据时间" min-width="120" />
      <el-table-column prop="documentNo" label="单据编号" min-width="180" />
    </NormalTable>
  </div>
  <h1>客户交易记录</h1>
  <tree-table-example />
</template>

<script lang="ts" setup>
import { ref } from 'vue'
import NormalTable from '@/components/normaltable/NormalTable.vue'
import TreeTableExample from './TreeTableExample.vue'

// 表格列配置
const tableColumns = ref([
  { prop: 'belongOrg', label: '所属组织', minWidth: 120 },
  { prop: 'supplier', label: '供应商', minWidth: 120 },
  { prop: 'documentTime', label: '单据时间', minWidth: 120 },
  { prop: 'documentNo', label: '单据编号', minWidth: 180 }
])

// 模拟获取供应商单据数据的接口
const getSupplierDocuments = (params: any) => {
  return new Promise((resolve) => {
    const mockData = {
      content: Array.from({ length: 30 }, (_, index) => ({
        id: index + 1,
        belongOrg: '默认组织',
        supplier: `供应商${index + 1}`,
        documentTime: '2024-10-24',
        documentNo: `CGDD2410241254${index.toString().padStart(3, '0')}`
      })),
      pageable: {
        pageSize: params.size,
        pageNumber: params.page - 1
      },
      totalElements: 30
    }

    resolve({
      data: mockData
    })
  })
}

const normalTableRef = ref()
const tableParams = ref({})

const fetchData = () => {
  normalTableRef.value?.getTableData()
  console.log('刷新表格')
}
</script>

<style scoped>
.supplier-document-page {
  padding: 20px;
  height: 100%;
  display: flex;
  flex-direction: column;
}

.page-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 16px;
  flex-shrink: 0;
}

.page-header h1 {
  margin: 0;
}

/* 确保表格容器占满剩余空间 */
:deep(.table-container) {
  flex: 1;
  display: flex;
  flex-direction: column;
}

/* 确保el-table占满容器 */
:deep(.el-table) {
  flex: 1;
}

/* 如果表格数据很少时，确保表格仍然占满高度 */
:deep(.el-table__body-wrapper) {
  flex: 1;
}
</style>
