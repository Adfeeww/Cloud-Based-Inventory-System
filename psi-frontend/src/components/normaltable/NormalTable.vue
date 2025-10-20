<template>
  <el-table
    ref="tableRef"
    v-loading="loading"
    :data="tableData"
    v-bind="$attrs"
    row-key="id"
    class="normal-table"
    border:="true"
    @select="handleSelectChange"
    @select-all="handleSelectAllChange"
  >
    <!-- 多选 -->
    <el-table-column
      v-if="props.isMultipleSelect"
      :selectable="props?.selectable ?? undefined"
      type="selection"
      width="55"
      fixed
    />
    <!-- 单选 -->
    <el-table-column v-if="props.isSingleSelect" width="55" fixed>
      <template #default="scope">
        <el-radio
          v-model="selectedRadio"
          :label="toRaw(scope.row.id)"
          @change="handleSingleSelect([scope.row])"
        >
          &nbsp;
        </el-radio>
      </template>
    </el-table-column>
    <!-- expand插槽 -->
    <slot name="expand"></slot>
    <!-- 序号 -->
    <el-table-column v-if="isShowIndex" fixed type="index" :index="index" label="序号" width="60" />
    <slot></slot>

    <!-- 空状态 -->
    <template #empty>
      <div class="table-empty">
        <iconpark-icon name="empty" size="100" />
        <div>{{ emptyText }}</div>
      </div>
    </template>
  </el-table>

  <!-- 分页 -->
  <div v-if="props.pageable">
    <el-pagination
      class="tablePagination"
      size="small"
      v-model:current-page="pagehelper.page"
      v-model:page-size="pagehelper.size"
      v-model:total="pagehelper.totalElements"
      :page-sizes="[10, 20, 50, 100]"
      layout="prev, pager, next, jumper, sizes, total"
      :pager-count="props.pagerCount || 7"
      @size-change="getTableData(true)"
      @current-change="getTableData(true)"
    />
  </div>
</template>

<script lang="ts" setup>
import { nextTick, reactive, ref, toRaw } from 'vue'
import { ElTable } from 'element-plus'
import { isEqual } from 'lodash-es'

interface Props {
  /** 是否多选 */
  isMultipleSelect?: boolean
  /** 是否单选 */
  isSingleSelect?: boolean
  /** 是否显示序号 */
  isShowIndex?: boolean
  /** 是否分页 */
  pageable?: boolean
  /** 接口传参（查询参数） */
  params: Record<string, any>
  /** 是否展示loading */
  isShowLoading?: boolean
  /** 已选数据条数 */
  selectedLength?: number
  /** 页码数量 */
  pagerCount?: number
  /** 是否比较两次表格是否相等 */
  compare?: boolean
  /** 行数据自动勾选条件 */
  autoSelect?: (row: any) => boolean
  /** 接口 */
  api: (params: any) => Promise<any>
  /** 接口回调 */
  dataCallBack?: (data: any) => any
  /** 多选勾选条件 */
  selectable?: (row: any) => boolean
  /** 勾选数组额外条件是否成立 */
  extraSelectable?: boolean
  /** 排除项数组额外条件是否成立 */
  extraUnselectable?: boolean
  /** 是否显示已选条数 */
  isShowSelectedLength?: boolean
  /** 空内容文本 */
  emptyText?: string
}

const props = withDefaults(defineProps<Props>(), {
  isMultipleSelect: false,
  isSingleSelect: false,
  pageable: true,
  isShowIndex: true,
  isShowLoading: false,
  extraSelectable: true,
  extraUnselectable: true,
  compare: true,
  isShowSelectedLength: true,
  emptyText: '暂无数据'
})

const emits = defineEmits(['selectChange', 'updateTotal', 'addSelect'])

const tableData = ref([])
const tableRef = ref<InstanceType<typeof ElTable>>()
const loading = ref(false)
const selectRowMap = ref(new Map())
const pagehelper = reactive({
  page: 1,
  size: 20,
  totalElements: 0
})

// 多选 选中数据
const selectedList = ref([])
// 单选 选中的数据
const selectedRadio = ref()
// 取消勾选的数据
const unSelectRowMap = ref(new Map())
// // 突破selectable授权勾选
// const auth = ref(false)
// // 原selectable规则
// const originalSelectable = props.selectable

// // 能否勾选函数
// function ableToSelect(row: any) {
//   if (auth.value)
//     return true // 强制勾选
//   if (originalSelectable)
//     return originalSelectable(row) // 原逻辑
//   return true // 默认可选
// };

// 序号
function index(val) {
  return (pagehelper.page - 1) * pagehelper.size + val + 1
}

// 单选按钮change事件
function handleSingleSelect(val) {
  selectedList.value = val
  emits('selectChange', selectedList.value)
}

// 选择单条数据
function handleSelectChange(_val: any, row: any) {
  const checked = selectRowMap.value.has(row.id) || props?.autoSelect?.(row)

  if (checked) {
    selectRowMap.value.delete(row.id)
    if (props.extraUnselectable) unSelectRowMap.value.set(row.id, row)
    emits('addSelect', row.id, -1)
  } else {
    if (props?.selectable?.(row)) selectRowMap.value.set(row.id, row)
    emits('addSelect', row.id, 1)
  }
  emits('selectChange', Array.from(selectRowMap.value.values()))
}

// 全选
function handleSelectAllChange(val: any) {
  tableData.value.forEach((row: any) => {
    if (val.length !== tableData.value.length) {
      // 取消全选 只有选中的需要改变状态
      if (isChecked(row)) {
        onRowSelectChange(row)
        emits('addSelect', row.id, -1)
      }
    } else {
      // 全选 只有未选中的才需要改变状态
      if (!isChecked(row) && props?.selectable?.(row)) {
        onRowSelectChange(row)
        emits('addSelect', row.id, 1)
      }
    }
  })
  emits('selectChange', Array.from(selectRowMap.value.values()))
}

function isChecked(row: any) {
  return selectRowMap.value.has(row.id)
}

function onRowSelectChange(row: any, isSelect?: boolean) {
  if (isSelect === undefined) {
    if (selectRowMap.value.has(row.id) || props?.autoSelect?.(row)) {
      selectRowMap.value.delete(row.id)

      if (props.extraUnselectable) unSelectRowMap.value.set(row.id, row)
      tableRef.value!.toggleRowSelection(row, false)
    } else {
      if (props.extraSelectable) selectRowMap.value.set(row.id, row)

      tableRef.value!.toggleRowSelection(row, true)
    }
  } else {
    if (isSelect) {
      if (props.extraSelectable) selectRowMap.value.set(row.id, row)
      unSelectRowMap.value.delete(row.id)
    } else {
      selectRowMap.value.delete(row.id)
      if (props.extraUnselectable) unSelectRowMap.value.set(row.id, row)
    }
    tableRef.value!.toggleRowSelection(row, isSelect)
  }
}

function getTableData(isPageChange?: boolean) {
  if (props.isShowLoading) loading.value = true
  const params = props.pageable ? Object.assign(props.params, pagehelper) : props.params

  return new Promise((resolve) => {
    props.api(params).then((res) => {
      const { data } = res
      const content = props.dataCallBack ? props.dataCallBack(data.content) : data.content

      // 只有页数变化，保留已勾选的行
      if (!isPageChange) {
        const validIds = new Set(content.map((row: any) => row.id))

        for (const id of selectRowMap.value.keys()) {
          if (!validIds.has(id)) selectRowMap.value.delete(id)
        }
      }

      if (props.compare) {
        if (!isEqual(tableData.value, content)) tableData.value = content
      } else {
        tableData.value = content
      }

      if (props.isMultipleSelect) {
        nextTick(() => {
          content.forEach((row: any) => {
            const checked = selectRowMap.value.has(row.id) || props?.autoSelect?.(row)

            if (checked) {
              // auth.value = true
              tableRef.value?.toggleRowSelection(row, true)
              if (props?.selectable?.(row)) selectRowMap.value.set(row.id, row)
              // auth.value = false
            }
          })
        })
      }
      pagehelper.size = data.pageable.pageSize
      pagehelper.page = data.pageable.pageNumber + 1
      pagehelper.totalElements = data.totalElements
      emits('updateTotal', pagehelper.totalElements)
      loading.value = false
      resolve(data)
    })
  })
}

/** 清除已选项 */
function clearSelected() {
  selectRowMap.value.clear()
  unSelectRowMap.value.clear()
  tableRef.value!.clearSelection()
}

// 搜索
function search() {
  pagehelper.page = 1
  getTableData()
}

defineExpose({
  getTableData,
  search,
  pagehelper,
  tableData,
  tableRef,
  unSelectRowMap,
  selectRowMap,
  onRowSelectChange,
  clearSelected
})
</script>

<style scoped>
.normal-table {
  width: 100%;
}
</style>
