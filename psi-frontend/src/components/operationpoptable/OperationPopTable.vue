<template>
  <!-- 主弹窗 -->
  <el-dialog v-model="visible" title="商品列表" width="40%" class="operation-pop-dialog">
    <!-- 表格 -->
    <div class="table-container">
      <el-table
        ref="mainTable"
        :data="filteredData"
        row-key="id"
        border
        :tree-props="{ children: 'children' }"
        :default-expand-all="false"
        style="width: 100%"
      >
        <!-- 展开列 -->
        <el-table-column type="expand">
          <template #default="{ row }">
            <el-table
              :data="row.children"
              row-key="id"
              border
              style="width: 100%"
              @selection-change="(sel) => handleChildSelectChange(row, sel)"
            >
              <el-table-column type="selection" width="50" />
              <el-table-column prop="name" label="商品名称" />
              <el-table-column prop="code" label="商品编号" />
              <el-table-column prop="model" label="规格型号" />
              <el-table-column prop="category" label="商品分类" />
              <el-table-column prop="brand" label="商品品牌" />
              <el-table-column prop="unit" label="商品单位" />
              <el-table-column prop="purchasePrice" label="采购价格" />
              <el-table-column prop="salePrice" label="销售价格" />
              <el-table-column prop="barcode" label="商品条码" />
              <el-table-column label="数量" width="100">
                <template #default="{ row }">
                  <el-input-number
                    v-model="row.quantity"
                    :min="0"
                    :controls="false"
                    size="small"
                    style="width: 80px"
                  />
                </template>
              </el-table-column>
            </el-table>
          </template>
        </el-table-column>

        <!-- 选择 + 不可拖动列 -->
        <el-table-column type="selection" width="50" />
        <el-table-column prop="name" label="商品名称" width="150" fixed="left" />
        <el-table-column prop="code" label="商品编号" />
        <el-table-column prop="model" label="规格型号" />
        <el-table-column prop="category" label="商品分类" />
        <el-table-column prop="brand" label="商品品牌" />
        <el-table-column prop="unit" label="商品单位" />
        <el-table-column prop="purchasePrice" label="采购价格" />
        <el-table-column prop="salePrice" label="销售价格" />
        <el-table-column prop="barcode" label="商品条码" />
        <el-table-column label="数量" width="100" fixed="right">
          <template #default="{ row }">
            <el-input-number
              v-model="row.quantity"
              :min="0"
              :controls="false"
              size="small"
              style="width: 80px"
            />
          </template>
        </el-table-column>
      </el-table>
    </div>

    <!-- 分页 -->
    <div class="pagination-container">
      <el-pagination
        v-model:current-page="pagination.page"
        v-model:page-size="pagination.pageSize"
        :page-sizes="[30, 60, 90]"
        layout="total, sizes, prev, pager, next, jumper"
        :total="filteredData.length"
      />
    </div>

    <!-- 底部按钮 -->
    <template #footer>
      <div class="dialog-footer">
        <el-button @click="toggleSearchPopup">
          <el-icon><MoreFilled /></el-icon>
        </el-button>

        <div class="right-buttons">
          <el-button @click="cancel">取消</el-button>
          <el-button type="primary" @click="handleConfirm">选择</el-button>
          <el-button type="success" @click="addItem">新增商品</el-button>
        </div>
      </div>
    </template>

    <!-- 内嵌搜索小弹窗 -->
    <div class="search-popup-container" v-if="showSearchPopup">
      <SearchPopup
        :options="selectOptions"
        @close="showSearchPopup = false"
        @search="handleSearch"
      />
    </div>
  </el-dialog>
</template>

<script setup lang="ts">
import { ref, onMounted } from 'vue'
import { ElMessage } from 'element-plus'
import { Checked, MoreFilled } from '@element-plus/icons-vue'
import SearchPopup from './SearchPopup.vue'

const visible = ref(true)

//导出事件定义
const emit = defineEmits(['confirm'])

// 模拟数据（未来可替换API）
const productList = ref([
  {
    id: 1,
    name: '办公剪刀',
    code: '001',
    model: 'M1',
    category: '办公用品',
    brand: '得力',
    unit: '把',
    purchasePrice: 8,
    salePrice: 12,
    barcode: '111111',
    quantity: 0,
    checked: false,
    children: [
      {
        id: 11,
        name: '办公剪刀-大号',
        code: '001-A',
        model: 'M1-L',
        category: '办公用品',
        brand: '得力',
        unit: '把',
        purchasePrice: 10,
        salePrice: 14,
        barcode: '111112',
        quantity: 0,
        checked: false
      },
      {
        id: 12,
        name: '办公剪刀-小号',
        code: '001-B',
        model: 'M1-S',
        category: '办公用品',
        brand: '得力',
        unit: '把',
        purchasePrice: 6,
        salePrice: 10,
        barcode: '111113',
        quantity: 0,
        checked: false
      }
    ]
  },
  {
    id: 2,
    name: '订书机',
    code: '002',
    model: 'ST10',
    category: '办公用品',
    brand: '晨光',
    unit: '台',
    purchasePrice: 18,
    salePrice: 28,
    barcode: '222222',
    quantity: 0,
    checked: false
  }
])

// 数据副本
const filteredData = ref([...productList.value])

// 分页
const pagination = ref({
  page: 1,
  pageSize: 30
})

// 搜索弹窗
const showSearchPopup = ref(false)

// 下拉选项
const selectOptions = ref({
  categories: [] as string[],
  brands: [] as string[],
  types: [] as string[]
})

// 提取选项（自动从商品中收集）
const extractOptions = () => {
  const cats = new Set<string>()
  const brands = new Set<string>()
  const types = new Set<string>()
  const traverse = (list: any[]) => {
    list.forEach((i) => {
      cats.add(i.category)
      brands.add(i.brand)
      if (i.model) types.add(i.model)
      if (i.children) traverse(i.children)
    })
  }
  traverse(productList.value)
  selectOptions.value = {
    categories: Array.from(cats),
    brands: Array.from(brands),
    types: Array.from(types)
  }
}

// 子商品选中变化 → 更新父节点半选状态
const handleChildSelectChange = (parent: any, selectedChildren: any[]) => {
  if (!parent.children) return
  const total = parent.children.length
  const selectedCount = selectedChildren.length

  if (selectedCount === 0) {
    parent._selected = false
    parent._indeterminate = false
  } else if (selectedCount < total) {
    parent._selected = false
    parent._indeterminate = true
  } else {
    parent._selected = true
    parent._indeterminate = false
  }
}

// 搜索
const handleSearch = async (filters: Record<string, any>) => {
  showSearchPopup.value = false
  ElMessage.info('正在搜索...')

  // 预留API接入接口
  const results = await fetchProducts(filters)

  filteredData.value = results
  ElMessage.success('搜索完成！')
}

// 模拟异步API函数
async function fetchProducts(filters: Record<string, any>) {
  console.log('调用API参数:', filters)
  await new Promise((res) => setTimeout(res, 400)) // 模拟延迟

  return productList.value.filter((item) => {
    const matchText =
      (!filters.keyword ||
        item.name.includes(filters.keyword) ||
        item.code.includes(filters.keyword) ||
        item.barcode.includes(filters.keyword)) &&
      (!filters.category || item.category === filters.category) &&
      (!filters.brand || item.brand === filters.brand) &&
      (!filters.type || item.model === filters.type)
    return matchText
  })
}

function handleConfirm() {
  const selected: any[] = []
  // 遍历所有商品
  filteredData.value.forEach((item) => {
    // 若父节点无 children，但被选中，则加入
    if (!item.children && item.checked) {
      selected.push(item)
    }
    // 若有子节点，则检查子节点
    if (item.children && item.children.length) {
      item.children.forEach((child: any) => {
        if (child.checked) {
          selected.push({
            parentId: item.id,
            ...child
          })
        }
      })
    }
  })

  emit('confirm', selected)
  visible.value = false // 关闭弹窗
}

// 其他按钮逻辑
const cancel = () => (visible.value = false)
const selectItems = () => ElMessage.success('已选择商品！')
const addItem = () => ElMessage.info('新增商品功能开发中')

const toggleSearchPopup = () => {
  showSearchPopup.value = !showSearchPopup.value
}

onMounted(extractOptions)
</script>

<style scoped>
.table-container {
  overflow-x: auto;
  max-height: 400px;
}
.pagination-container {
  text-align: center;
  margin-top: 10px;
}
.dialog-footer {
  display: flex;
  justify-content: space-between;
  align-items: center;
}
.right-buttons {
  display: flex;
  gap: 10px;
}
.search-popup-container {
  position: absolute;
  bottom: 20px;
  left: 20px;
  z-index: 3001;
}
</style>
