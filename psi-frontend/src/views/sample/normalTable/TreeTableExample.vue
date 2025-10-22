<template>
  <div class="cct area">
    <!-- 使用 NormalTable 组件替代原有的 el-table -->
    <NormalTable
      ref="normalTableRef"
      :tabdata="treeData"
      :tabdatacolumns="tableColumns"
      :tabattr="tableAttr"
      :api="fetchTableData"
      :data-call-back="dataCallBack"
      @page-change="handlePageChange"
    >
      <!-- 自定义表格内容 -->
      <template #customercell="{ column, row }">
        <template v-if="column.prop === 'name' && row.level > 0">
          <span style="margin-left: 20px">↳ {{ row.name }}</span>
        </template>
        <template v-else-if="column.prop !== 'operate'">
          {{ row[column.prop] }}
        </template>
      </template>
    </NormalTable>
  </div>
</template>

<script lang="ts" setup>
import { ref, reactive, computed, onMounted } from 'vue'
import { ElMessage } from 'element-plus'
import NormalTable from '@/components/normaltable/NormalTable.vue'

// 响应式数据
const searchFrom = reactive({
  customer: null,
  type: 0,
  startTime: '',
  endTime: ''
})

const normalTableRef = ref()
// 创建默认的表格数据结构 - 修正为符合 PageDTO 接口的结构
const treeData = ref({
  rows: [],
  total: 0,
  pageIndex: 1,
  pageSize: 20,
  pages: 0
})
const tableType = ref(0)

// 计算属性：动态列配置
const tableColumns = computed(() => {
  const baseColumns = [
    { align: 'center', width: '48' }, // 空出第一列，用于展示树形结构的展开箭头
    { prop: 'bill', label: '单据类型', align: 'center', width: '120' },
    { prop: 'frameData', label: '所属组织', align: 'center', width: '120' },
    { prop: 'time', label: '单据时间', align: 'center', width: '120' },
    { prop: 'number', label: '单据编号', align: 'center', width: '180' },
    { prop: 'total', label: '单据金额', align: 'center', width: '100' },
    { prop: 'discount', label: '优惠金额', align: 'center', width: '100' },
    { prop: 'actual', label: '应收金额', align: 'center', width: '100' },
    { prop: 'money', label: '实收金额', align: 'center', width: '100' },
    { prop: 'balance', label: '应收款余额', align: 'center', width: '100' },
    { prop: 'data', label: '备注', align: 'center', width: '200' }
  ]
  return baseColumns
})

// 表格属性配置
const tableAttr = computed(() => ({
  'row-key': 'key',
  'tree-props': {
    children: 'children'
  },
  'default-expand-all': false,
  // 保留原有的树形表格样式
  'row-class-name': ({ row }) => {
    return row.level === 1 ? 'el-table__row--level-1' : ''
  }
}))

// 初始化日期
const init = () => {
  const today = new Date()
  const startDate = new Date()
  startDate.setDate(today.getDate() - 30) // 默认30天前

  searchFrom.startTime = formatDate(startDate)
  searchFrom.endTime = formatDate(today)
}

// 日期格式化函数
const formatDate = (date: Date) => {
  const year = date.getFullYear()
  const month = String(date.getMonth() + 1).padStart(2, '0')
  const day = String(date.getDate()).padStart(2, '0')
  return `${year}-${month}-${day}`
}

// 模拟获取供应商单据数据的接口 - 修正数据结构
const getSupplierDocuments = (params: any) => {
  return new Promise((resolve) => {
    // 生成树形结构数据
    const generateTreeData = () => {
      const data = []
      let keyCounter = 1

      // 生成5个主单据
      for (let i = 0; i < 20; i++) {
        const mainDoc = {
          key: keyCounter++,
          id: keyCounter,
          bill: `采购订单(主)`,
          frameData: `组织${i + 1}`,
          time: `2024-10-${String(i + 1).padStart(2, '0')}`,
          number: `CGDD2410241254${i.toString().padStart(3, '0')}`,
          data: `主单据备注${i + 1}`,
          level: 0,
          children: [] as any[]
        }

        // 添加子节点
        mainDoc.children = Array.from({ length: 3 }, () => ({
          key: keyCounter++,
          id: keyCounter,
          price: (Math.random() * 100 + 10).toFixed(2),
          nums: Math.floor(Math.random() * 10 + 1),
          dsc: (Math.random() * 50).toFixed(2),
          total: (Math.random() * 10000 + 1000).toFixed(2),
          discount: (Math.random() * 500).toFixed(2),
          actual: (Math.random() * 9500 + 1000).toFixed(2),
          money: (Math.random() * 9000 + 1000).toFixed(2),
          balance: (Math.random() * 1000).toFixed(2),
          level: 1,
          data: `主单据备注${i + 1}`
        }))

        data.push(mainDoc)
      }

      return data
    }

    const treeContent = generateTreeData()
    const mockData = {
      content: treeContent,
      pageable: {
        pageSize: params.size || 20,
        pageNumber: params.page ?? 1
      },
      totalElements: treeContent.length
    }

    // 模拟网络延迟
    setTimeout(() => {
      resolve({
        data: mockData
      })
    }, 500)
  })
}

// 数据获取函数（传递给 NormalTable）
const fetchTableData = async (params: any) => {
  try {
    // 使用统一的 mock 接口
    const result: any = await getSupplierDocuments(params)

    // 更新表格类型
    tableType.value = searchFrom.type

    // 返回符合 NormalTable 期望的格式
    return {
      data: {
        content: result.data.content,
        totalElements: result.data.totalElements,
        total: result.data.totalElements,
        rows: result.data.content,
        pageable: result.data.pageable
      }
    }
  } catch (error) {
    console.error('获取数据失败:', error)
    ElMessage({ type: 'error', message: '获取数据失败!' })
    throw error
  }
}

// 数据回调函数 - 修正为处理树形数据
const dataCallBack = (data: any) => {
  // 对于树形数据，直接返回 content 数组
  // NormalTable 会自动处理树形结构
  return data.content || data.rows || data || []
}

// 分页变化处理
const handlePageChange = (pageData: any) => {
  console.log('分页变化:', pageData)
  // 如果需要处理分页逻辑，可以在这里添加
}

// 组件挂载
onMounted(() => {
  init()
  // 组件挂载后自动加载一次数据（可选）
  setTimeout(() => {
    if (normalTableRef.value) {
      normalTableRef.value.getTableData()
    }
  }, 1000)
})
</script>

<style scoped>
.layout {
  display: flex;
  justify-content: space-between;
}

/* 保留原有的树形表格样式 */
:deep(.el-table .el-table__row--level-1) {
  background: #fcfcfc;
}

/* 调整 NormalTable 容器高度 */
:deep(.table-container) {
  height: calc(100% - 60px) !important;
}
</style>
