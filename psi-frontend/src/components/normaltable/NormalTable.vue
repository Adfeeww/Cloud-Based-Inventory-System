<template>
  <section class="table-container">
    <!-- 表格顶部 -->
    <section class="table-header">
      <h3 v-if="tabtitle">{{ tabtitle }}</h3>
      <h3 v-else></h3>
      <!-- 顶部插槽，用于支持扩展顶部操作栏 -->
      <section class="header-slot">
        <slot name="header" :table="tableRef" :props="props"></slot>
      </section>
    </section>
    <!-- 表格主体 -->
    <el-table
      ref="tableRef"
      class="table-content"
      border
      :data="tabdata.rows"
      :="reltabattr"
      v-loading="loading"
    >
      <!-- 多选列 -->
      <el-table-column v-if="istabmultiple" type="selection" width="55" />
      <!-- 自定义展开行 -->
      <el-table-column v-if="istabexpand" fixed type="expand" width="30">
        <template #default="scope">
          <!-- 声明一个具名插槽，用于支持外部自定义扩展行显示内容 -->
          <slot name="customerexpand" :row="scope.row"></slot>
        </template>
      </el-table-column>
      <!-- 序号列 -->
      <el-table-column v-if="istabseq" fixed type="index" label="序号" width="60" :index="index" />
      <!-- 数据列 -->
      <el-table-column
        v-for="(column, index) in tabdatacolumns"
        :key="column.prop || index"
        :="column"
      >
        <template #default="scope">
          <!-- 声明一个具名插槽，用于支持外部自定义单元格显示内容 -->
          <slot
            name="customercell"
            :column="column"
            :prop="column.prop"
            :index="scope.$index"
            :row="scope.row"
          >
            <!-- 数据列 -->
            <template v-if="column.prop !== 'operate'">
              {{ scope.row[column.prop] }}
            </template>
            <!-- 操作列 -->
            <template v-else>
              <el-button
                v-for="(btn, index) in taboperbtns"
                :key="btn.text || index"
                :size="btn.attr?.size || tabopercolumnattr?.size"
                :="btn.attr"
                @click="emit('taboper-click', scope.$index, scope.row, btn.evtname)"
              >
                {{ btn.text }}
              </el-button>
            </template>
          </slot>
        </template>
      </el-table-column>

      <!-- 空状态 -->
      <template #empty>
        <div class="table-empty">
          <div>{{ emptyText }}</div>
        </div>
      </template>
    </el-table>

    <!-- 表格底部 -->
    <section class="table-footer">
      <!-- 分页组件 -->
      <el-pagination
        v-if="istabpage"
        class="tablePagination"
        size="small"
        layout="prev, pager, next, jumper, sizes, total"
        :page-sizes="[10, 20, 50, 100]"
        :total="pagehelper.totalElements"
        v-model:current-page="pagehelper.page"
        v-model:page-size="pagehelper.size"
        :pager-count="pagerCount || 7"
        @size-change="handlePageSizeChange"
        @current-change="handleCurrentPageChange"
      />
      <!-- 底部插槽，用于支持扩展底部操作栏或表格底部标注 -->
      <section class="footer-slot">
        <slot name="footer" :table="tableRef" :props="props"></slot>
      </section>
    </section>
  </section>
</template>

<script setup lang="ts" generic="T extends Object">
import { type PropType, computed, ref, reactive, onMounted, watch } from 'vue'
import type { TableInstance } from 'element-plus'
import { isEqual } from 'lodash-es'
import {
  type MyTableAttr,
  type MyTableColumn,
  type MyTableOperationsColumn,
  type MyTableOperationsBtn,
  type PageDTO,
  createMyTableOperationsColumn,
  createPageDTO
} from './type'

// el-table的引用
const tableRef = ref<TableInstance>()

// 组件属性定义
const props = defineProps({
  /** 表格标题, 默认无标题 */
  tabtitle: String,
  /** 是否显示自定义展开行，默认不显示 */
  istabexpand: {
    type: Boolean,
    default: false
  },
  /** 是否显示序号列，默认不显示 */
  istabseq: {
    type: Boolean,
    default: false
  },
  /** 是否开启多选，默认不开启 */
  istabmultiple: {
    type: Boolean,
    default: false
  },
  /** 是否开启分页，默认开启 */
  istabpage: {
    type: Boolean,
    default: true
  },
  /** 表格属性 */
  tabattr: Object as PropType<MyTableAttr>,
  /** 表格列数据 */
  tabdatacolumns: Array as PropType<MyTableColumn[]>,
  /** 表格数据 */
  tabdata: {
    type: Object as PropType<PageDTO<T>>,
    default: () => createPageDTO()
  },
  /** 表操作列按钮数据 */
  taboperbtns: {
    type: Array as PropType<MyTableOperationsBtn[]>,
    default: () => []
  },
  /** 是否展示loading */
  isShowLoading: {
    type: Boolean,
    default: false
  },
  /** 接口传参（查询参数） */
  params: {
    type: Object as PropType<Record<string, any>>,
    default: () => ({})
  },
  /** 是否自动加载数据 */
  autoLoad: {
    type: Boolean,
    default: true
  },
  /** 接口 */
  api: Function as PropType<(params: any) => Promise<any>>,
  /** 接口回调 */
  dataCallBack: Function as PropType<(data: any) => any>,
  /** 是否比较两次表格是否相等 */
  compare: {
    type: Boolean,
    default: true
  },
  /** 空内容文本 */
  emptyText: {
    type: String,
    default: '暂无数据'
  },
  /** 页码数量 */
  pagerCount: {
    type: Number,
    default: 1
  }
})

/**
 * 合并表格默认属性与传入属性
 */
const reltabattr = computed<MyTableAttr>(() => {
  // 默认属性
  const defaultAttrs: MyTableAttr = {
    psize: 'default',
    border: true,
    'header-cell-style': { textAlign: 'center' },
    'cell-style': { textAlign: 'center' }
  }
  return {
    ...defaultAttrs,
    ...props.tabattr
  }
})

/**
 * 合并操作列默认属性与传入属性
 */
const tabopercolumnattr = computed<MyTableOperationsColumn>(() => {
  const defaultCol = createMyTableOperationsColumn()
  if (props.tabdatacolumns) {
    const col = props.tabdatacolumns.find((column) => column.prop === 'operate')
    if (col) {
      return { ...defaultCol, ...col }
    }
  }
  return defaultCol
})

// 响应式数据
const loading = ref(false)
const pagehelper = reactive({
  page: 1,
  size: 20,
  totalElements: 0
})

// 序号计算
function index(val: number) {
  return (pagehelper.page - 1) * pagehelper.size + val + 1
}

/**
 * 声明emit事件 - 移除了行双击事件
 */
const emit = defineEmits<{
  /** 分页事件 */
  (event: 'page-change', data: PageDTO<T>): void
  /** 操作栏点击事件 */
  (event: 'taboper-click', index: number, row: T, evtname: string): void
  /** 更新总数事件 */
  (event: 'updateTotal', total: number): void
  // 移除了 'row-dbclick' 事件
}>()

/**
 * 获取表格数据
 */
async function getTableData(isPageChange?: boolean) {
  if (!props.api) return

  if (props.isShowLoading) loading.value = true

  const params = props.istabpage
    ? Object.assign({}, props.params, {
        page: pagehelper.page,
        size: pagehelper.size
      })
    : props.params

  try {
    const res = await props.api(params)
    console.log('API返回数据:', res) // 待删除
    const { data } = res
    console.log('解析后的data:', data) // 待删除
    const content = props.dataCallBack
      ? props.dataCallBack(data.content || data.rows || data)
      : data.content || data.rows || data

    // 数据比较逻辑
    if (props.compare) {
      if (!isEqual(props.tabdata.rows, content)) {
        props.tabdata.rows = content
      }
    } else {
      props.tabdata.rows = content
    }

    // 更新分页信息
    if (props.istabpage && data) {
      pagehelper.size = data.pageable?.pageSize || data.size || pagehelper.size
      pagehelper.page = data.pageable?.pageNumber + 1 || data.page || pagehelper.page
      pagehelper.totalElements = data.totalElements || data.total || pagehelper.totalElements
      emit('updateTotal', pagehelper.totalElements)
    }
  } catch (error) {
    console.error('获取表格数据失败:', error)
  } finally {
    loading.value = false
  }
}

/**
 * 搜索方法
 */
function search() {
  pagehelper.page = 1
  getTableData()
}

/**
 * 每页数据条数发生改变时候触发
 * @param val 每页数据条数
 */
const handlePageSizeChange = (val: number) => {
  pagehelper.size = val
  pagehelper.page = 1
  getTableData(true)
}

/**
 * 页码发生改变时候触发
 * @param val 当前页码
 */
const handleCurrentPageChange = (val: number) => {
  pagehelper.page = val
  getTableData(true)
}

// 监听参数变化，自动重新加载数据
watch(
  () => props.params,
  () => {
    if (props.autoLoad) {
      pagehelper.page = 1
      getTableData()
    }
  },
  { deep: true }
)

// 组件挂载时自动加载数据
onMounted(() => {
  if (props.autoLoad && props.api) {
    getTableData()
  }
})

// 暴露方法给父组件
defineExpose({
  getTableData,
  search,
  pagehelper,
  tableData: () => props.tabdata.rows,
  tableRef,
  // 树形表格相关方法
  toggleRowExpansion: (row, expanded) => {
    tableRef.value?.toggleRowExpansion(row, expanded)
  },
  setCurrentRow: (row) => {
    tableRef.value?.setCurrentRow(row)
  },
  clearSelection: () => {
    tableRef.value?.clearSelection()
  },
  getSelectionRows: () => {
    return tableRef.value?.getSelectionRows() || []
  }
})
</script>

<style lang="scss" scoped>
.table-container {
  width: 100%;
  height: calc(100% - 80px);
  background-color: #ffffff;
  box-sizing: border-box;
}
.table-header {
  display: flex;
  flex-direction: row;
  justify-content: space-between;
  align-items: center;
  .header-slot {
    display: flex;
    justify-content: flex-end;
    gap: 10px;
    align-items: center;
  }
}
:deep(.el-scrollbar__view) {
  height: 100% !important;
}
.table-footer {
  padding: 1% 0.5%;
  display: flex;
  flex-direction: row;
  justify-content: space-between;
  align-items: flex-start;
  border: 1px solid #ebeef5;
  border-top: none;
  .footer-slot {
    display: flex;
    justify-content: flex-start;
    align-items: center;
    gap: 10px;
  }
}
/* 子节点背景色 */
:deep(.el-table .el-table__row--level-1) {
  background: #fcfcfc;
}
</style>
