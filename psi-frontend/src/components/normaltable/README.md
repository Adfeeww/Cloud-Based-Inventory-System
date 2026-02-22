# NormalTable 表格组件使用文档

## 组件概述

NormalTable 是一个基于 Element Plus Table 组件封装的增强型表格组件，主要实现了分页、多选、操作栏、自定义列等功能的封装。**封装的主要思路是通过数据驱动表格渲染，减少重复的界面代码编写和繁琐的交互处理逻辑**。

## 快速开始

### 1. 基础使用

#### 1.1 导入组件

```html
<script setup lang="ts">
  // 引入组件和类型
  import NormalTable from '@/components/normal-table/NormalTable.vue'
  import { createPageDTO, type PageDTO, type MyTableColumn } from '@/components/normal-table/type'
</script>
```

#### 1.2 定义必需属性

**表格列数据模型**：

```typescript
export interface MyTableColumn {
  /** 列标题 */
  label: string
  /** 列字段名 */
  prop: string
  /** 列宽度，不指定自适应宽度 */
  width?: string
  /** 最小列宽度 */
  'min-width'?: number
  /** 是否固定列 */
  fixed?: 'left' | 'right'
  /** 当内容过长被隐藏时显示tooltip */
  'show-overflow-tooltip'?: boolean
  /** 列对齐方式 */
  align?: 'left' | 'center' | 'right'
}
```

**表格数据模型**：

```typescript
export interface PageDTO<T> {
  /** 页码 */
  pageIndex: number
  /** 每页数据条数 */
  pageSize: number
  /** 数据总条数 */
  total: number
  /** 数据总页数 */
  pages?: number
  /** 当前页数据 */
  rows?: Array<T>
}
```

**示例代码**：

```html
<script setup lang="ts">
  import { ref } from 'vue'
  import NormalTable from '@/components/normal-table/NormalTable.vue'
  import { createPageDTO, type PageDTO, type MyTableColumn } from '@/components/normal-table/type'

  // 业务数据模型
  interface SampleData {
    id?: number
    name?: string
    date?: string
    state?: string
    city?: string
    address?: string
    zip?: number
  }

  // 定义列数据
  const tabdatacolumns: MyTableColumn[] = [
    {
      prop: 'name',
      label: '姓名',
      width: '80px',
      fixed: 'left'
    },
    {
      prop: 'date',
      label: '生日',
      width: '200px',
      align: 'center'
    },
    {
      prop: 'state',
      label: '省份',
      width: '150px'
    },
    {
      prop: 'address',
      label: '详细地址',
      width: '600px',
      'show-overflow-tooltip': true
    }
  ]

  // 定义表格数据
  const tabdata = ref<PageDTO<SampleData>>(createPageDTO())
</script>
```

#### 1.3 定义必需事件

```html
<script setup lang="ts">
  import { ref, onMounted } from 'vue'
  import { listall } from '@/apis/sample/index' // 你的API接口

  // 省略属性定义...

  /**
   * 加载数据
   */
  function loadData() {
    listall(
      {
        pageIndex: tabdata.value.pageIndex,
        pageSize: tabdata.value.pageSize
      },
      (data) => {
        tabdata.value = data
      },
      (error: any) => {
        console.log(error)
      }
    )
  }

  /**
   * 分页组件改变触发数据刷新
   */
  function handlePageChange(data: PageDTO<SampleData>) {
    tabdata.value.pageIndex = data.pageIndex
    tabdata.value.pageSize = data.pageSize
    loadData()
  }

  onMounted(() => {
    loadData()
  })
</script>
```

#### 1.4 编写组件标签

```html
<template>
  <normal-table
    :tabdatacolumns="tabdatacolumns"
    :tabdata="tabdata"
    @page-change="handlePageChange"
  />
</template>
```

### 2. 扩展属性配置

#### 2.1 表格标题

```html
<normal-table tabtitle="用户列表" ... />
```

#### 2.2 表格属性

```typescript
export interface MyTableAttr {
  /** 分页组件大小, 默认default */
  psize?: 'large' | 'default' | 'small'
  /** 表格高度，不指定自动适配表格高度 */
  height?: number
  /** 表格最大高度 */
  'max-height'?: number
  /** 是否显示斑马纹, 默认显示 */
  stripe?: boolean
  /** 是否显示纵向边框, 默认不显示 */
  border?: boolean
  /** 是否高亮当前选择行, 默认高亮 */
  'highlight-current-row'?: boolean
  /** 是否在表尾显示合计行, 默认不显示 */
  'show-summary'?: boolean
  // ... 更多属性
}
```

**使用示例**：

```html
<script setup lang="ts">
  import type { MyTableAttr } from '@/components/normal-table/type'

  const tabattr: MyTableAttr = {
    height: 400,
    'max-height': 600,
    stripe: true,
    border: true
  }
</script>

<template>
  <normal-table :tabattr="tabattr" ... />
</template>
```

#### 2.3 功能属性

```html
<normal-table
  :istabseq="true"        <!-- 显示序号列 -->
  :istabmultiple="true"   <!-- 开启多选 -->
  :istabpage="true"       <!-- 开启分页 -->
  :istabexpand="false"    <!-- 开启展开行 -->
  ...
/>
```

## 高级功能

### 3. 自定义列

通过 `customercell` 插槽自定义单元格内容：

```html
<template>
  <normal-table ...>
    <template #customercell="{ prop, row, column, index }">
      <!-- 对标签列特殊显示处理 -->
      <template v-if="prop === 'tag'">
        <el-tag :type="row[prop] === '成功' ? 'success' : 'danger'"> {{ row[prop] }} </el-tag>
      </template>

      <!-- 对状态列特殊处理 -->
      <template v-else-if="prop === 'status'">
        <el-icon v-if="row[prop] === '1'"><Check /></el-icon>
        <el-icon v-else><Close /></el-icon>
      </template>
    </template>
  </normal-table>
</template>
```

### 4. 多选功能

```html
<template>
  <normal-table :istabmultiple="true" @selection-change="handleSelectionChange" ... />
</template>

<script setup lang="ts">
  /**
   * 选择行数据发生变化事件处理
   */
  function handleSelectionChange(rows: SampleData[]) {
    console.log('选中行数据:', rows)
    // 执行批量操作逻辑
  }
</script>
```

### 5. 自定义页眉页脚

#### 5.1 自定义页眉

```html
<template>
  <normal-table ...>
    <template #header="{ table, props }">
      <el-input
        style="width: 200px"
        prefix-icon="Search"
        placeholder="输入搜索关键词"
        v-model="keywords"
      />
      <el-button type="primary" @click="handleSearch">搜索</el-button>
      <el-button @click="handleReset">重置</el-button>
    </template>
  </normal-table>
</template>
```

#### 5.2 自定义页脚

```html
<template>
  <normal-table ...>
    <template #footer="{ table, props }">
      <el-button type="primary" @click="handleSelectAll(table)">
        {{ isSelectAll ? '反选' : '全选' }}
      </el-button>
      <el-button @click="handleExport">导出数据</el-button>
      <span>已选择: {{ selectedCount }} 条</span>
    </template>
  </normal-table>
</template>

<script setup lang="ts">
  const isSelectAll = ref(false)
  const selectedCount = ref(0)

  function handleSelectAll(table: any) {
    table?.toggleAllSelection()
    isSelectAll.value = !isSelectAll.value
  }

  function handleExport() {
    // 导出逻辑
  }
</script>
```

### 6. 展开行功能

```html
<template>
  <normal-table :istabexpand="true" ...>
    <template #customerexpand="{ row }">
      <div style="padding: 20px; background: #f5f7fa;">
        <h4>详细信息</h4>
        <p>姓名: {{ row.name }}</p>
        <p>地址: {{ row.address }}</p>
        <p>创建时间: {{ row.createTime }}</p>
        <!-- 更多详细信息 -->
      </div>
    </template>
  </normal-table>
</template>
```

### 7. 树形表格

```html
<script setup lang="ts">
  const tabattr: MyTableAttr = {
    'row-key': 'id',
    'tree-props': {
      children: 'children',
      hasChildren: 'hasChildren'
    },
    lazy: true
  }
</script>

<template>
  <normal-table :tabattr="tabattr" ... />
</template>
```

## 组件方法

通过 `ref` 可以调用组件暴露的方法：

```html
<template>
  <normal-table ref="tableRef" ... />
</template>

<script setup lang="ts">
  import { ref } from 'vue'
  import type { TableInstance } from 'element-plus'

  const tableRef = ref<TableInstance>()

  // 获取表格数据
  const tableData = tableRef.value?.tableData()

  // 清除选择
  tableRef.value?.clearSelection()

  // 获取选中行
  const selectedRows = tableRef.value?.getSelectionRows()

  // 设置当前行
  tableRef.value?.setCurrentRow(someRow)

  // 切换行展开状态
  tableRef.value?.toggleRowExpansion(someRow, true)
</script>
```

## 样式定制

组件支持通过 CSS 变量和深度选择器进行样式定制：

```css
/* 修改表格行高度 */
:deep(.el-table .el-table__row) {
  height: 50px;
}

/* 修改表头样式 */
:deep(.el-table .el-table__header) {
  background-color: #f8f9fa;
}

/* 修改斑马纹颜色 */
:deep(.el-table .el-table__row--striped) {
  background-color: #fafafa;
}
```

## 注意事项

1. **数据更新**：表格数据更新需要通过 `@page-change` 事件或直接更新 `tabdata` 来实现
2. **列定义**：操作列的 `prop` 必须为 `'operate'`
3. **树形表格**：使用树形表格时必须指定 `row-key` 属性
4. **性能优化**：大数据量时建议开启虚拟滚动或分页

## 完整示例

```html
<template>
  <normal-table
    tabtitle="用户管理"
    :istabseq="true"
    :istabmultiple="true"
    :istabpage="true"
    :tabattr="tabattr"
    :tabdatacolumns="tabdatacolumns"
    :tabdata="tabdata"
    :taboperbtns="taboperbtns"
    @page-change="handlePageChange"
    @selection-change="handleSelectionChange"
    @row-dbclick="handleRowDbclick"
    @taboper-click="handleOperation"
  >
    <template #header>
      <el-input v-model="keywords" placeholder="搜索用户..." style="width: 300px" />
      <el-button type="primary" @click="handleSearch">搜索</el-button>
    </template>

    <template #customercell="{ prop, row }">
      <template v-if="prop === 'status'">
        <el-tag :type="row.status === '1' ? 'success' : 'danger'">
          {{ row.status === '1' ? '启用' : '禁用' }}
        </el-tag>
      </template>
    </template>
  </normal-table>
</template>
```
