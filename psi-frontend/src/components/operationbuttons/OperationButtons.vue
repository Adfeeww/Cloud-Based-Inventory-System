<!-- 主按钮组件 -->
<template>
  <div class="flex gap-2 justify-end">
    <el-button v-if="showAdd" type="primary" @click="openAddDialog">新增</el-button>

    <el-button v-if="showBatch" type="warning" @click="openBatchDialog">批量</el-button>

    <el-button v-if="showRefresh" type="info" @click="onRefresh">刷新</el-button>

    <!-- 新增弹窗 -->
    <AddDialog v-model:visible="addDialogVisible" />
    
    <!-- 批量操作弹窗 -->
    <el-dialog title="批量" v-model="batchDialogVisible" width="600px" :show-close="true">
      <div class="batch-content">
        <el-tabs v-model="activeTab" class="batch-tabs">
          <el-tab-pane label="导入数据" name="import">
            <div class="tab-content">
              <div class="tips-list">
                <div class="tip-item">
                  <span class="tip-number">1.</span>
                  <span class="tip-text">该功能适用于批量导入数据。</span>
                </div>
                <div class="tip-item">
                  <span class="tip-number">2.</span>
                  <span class="tip-text">您需要下载数据模板后使用Excel录入数据。</span>
                </div>
                <div class="tip-item">
                  <span class="tip-number">3.</span>
                  <span class="tip-text">录入数据时，请勿修改首行数据标题以及排序。</span>
                </div>
                <div class="tip-item">
                  <span class="tip-number">4.</span>
                  <span class="tip-text">请查阅使用文档获取字段格式内容以及相关导入须知。</span>
                </div>
                <div class="tip-item">
                  <span class="tip-number">5.</span>
                  <span class="tip-text">点击下方上传模板，选择您编辑好的模板文件即可。</span>
                </div>
              </div>
              <div class="button-group">
                <el-button class="download-btn" @click="downloadTemplate">下载模板</el-button>
                <el-upload
                  ref="uploadRef"
                  :auto-upload="false"
                  :show-file-list="false"
                  accept=".xlsx,.xls"
                  :on-change="handleFileChange"
                  style="display: inline-block;"
                >
                  <el-button type="primary" class="upload-btn">上传模板</el-button>
                </el-upload>
              </div>
              
              <!-- 上传数据预览 -->
              <div v-if="uploadedData.length > 0" class="upload-preview">
                <h4>上传数据预览 ({{ uploadedData.length }} 条记录)</h4>
                <el-table :data="uploadedData.slice(0, 5)" border style="width: 100%; margin-top: 10px;">
                  <el-table-column 
                    v-for="col in matchedColumns" 
                    :key="col.prop"
                    :prop="col.prop" 
                    :label="col.label" 
                    :width="col.width"
                  />
                </el-table>
                <div v-if="uploadedData.length > 5" class="preview-note">
                  仅显示前5条记录，共{{ uploadedData.length }}条
                </div>
                <div class="preview-actions">
                  <el-button type="primary" @click="confirmImport">确认导入</el-button>
                  <el-button @click="clearUploadedData">取消</el-button>
                </div>
              </div>
            </div>
          </el-tab-pane>
          <el-tab-pane label="导出数据" name="export">
            <div class="tab-content">
              <div class="export-content">
                <el-button type="primary" class="export-btn" @click="exportData">导出数据</el-button>
              </div>
            </div>
          </el-tab-pane>
        </el-tabs>
      </div>
    </el-dialog>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { utils, writeFileXLSX, read } from 'xlsx'
import AddDialog from './AddDialog.vue'

// 接收父组件传入的按钮显示控制
const props = defineProps({
  showAdd: { type: Boolean, default: true },
  showBatch: { type: Boolean, default: true },
  showRefresh: { type: Boolean, default: true },
  // 导出数据相关
  exportData: { type: Array, default: () => [] },
  exportFileName: { type: String, default: '数据导出' },
  // 表格列配置 - 用于生成模板
  tableColumns: { 
    type: Array, 
    default: () => [],
    // 期望的列配置格式: [{ prop: 'id', label: 'ID', type: 'number', width: 80 }, ...]
  },
  // 模板文件名
  templateFileName: { type: String, default: '数据导入模板' }
})

// 定义事件
const emit = defineEmits(['add', 'batch', 'refresh', 'export', 'import-data'])

// 控制弹窗
const addDialogVisible = ref(false)
const batchDialogVisible = ref(false)
const activeTab = ref('import')

// 上传相关数据
const uploadRef = ref(null)
const uploadedData = ref([])
const matchedColumns = ref([])

const openAddDialog = () => {
  addDialogVisible.value = true
  emit('add')
}

// 打开批量操作弹窗
const openBatchDialog = () => {
  batchDialogVisible.value = true
  activeTab.value = 'import' // 默认显示导入标签页
  emit('batch')
}

// 关闭批量操作弹窗
const closeBatchDialog = () => {
  batchDialogVisible.value = false
}

// 下载模板功能 - 根据表格组件列配置生成模板
const downloadTemplate = () => {
  try {
    // 获取表格列配置 - 从父组件或props传入
    const tableColumns = props.tableColumns || []
    
    if (tableColumns.length === 0) {
      console.warn('未找到表格列配置，使用默认模板')
      // 如果没有表格列配置，使用默认模板
      downloadDefaultTemplate()
      return
    }
    
    // 根据表格列配置生成模板数据
    const templateData = generateTemplateFromColumns(tableColumns)
    
    // 创建工作表
    const ws = utils.json_to_sheet(templateData)
    
    // 根据列配置设置列宽
    const colWidths = tableColumns.map(col => ({
      wch: col.width ? Math.max(col.width / 8, 10) : 15 // 将px转换为字符宽度，最小10
    }))
    ws['!cols'] = colWidths
    
    // 创建工作簿
    const wb = utils.book_new()
    utils.book_append_sheet(wb, ws, '数据导入模板')
    
    // 导出模板文件
    const fileName = props.templateFileName || '数据导入模板.xlsx'
    writeFileXLSX(wb, fileName)
    
    console.log('模板下载成功:', fileName)
  } catch (error) {
    console.error('模板下载失败:', error)
  }
}

// 根据表格列配置生成模板数据
const generateTemplateFromColumns = (columns) => {
  // 生成表头行
  const headerRow = {}
  columns.forEach(col => {
    if (col.prop && col.label) {
      headerRow[col.prop] = col.label
    }
  })
  
  // 生成示例数据行（最多3行）
  const exampleRows = []
  for (let i = 1; i <= 3; i++) {
    const row = {}
    columns.forEach(col => {
      if (col.prop) {
        // 根据列类型生成示例数据
        row[col.prop] = generateExampleValue(col, i)
      }
    })
    exampleRows.push(row)
  }
  
  return [headerRow, ...exampleRows]
}

// 根据列配置生成示例值
const generateExampleValue = (column, index) => {
  const { prop, type, label } = column
  
  // 根据列类型和名称生成合适的示例数据
  if (type === 'date' || prop.includes('date') || prop.includes('Date')) {
    return `2024-0${index}-0${index}`
  } else if (type === 'number' || prop.includes('id') || prop.includes('Id')) {
    return index.toString()
  } else if (prop.includes('phone') || prop.includes('Phone') || prop.includes('tel')) {
    return `1380013800${index}`
  } else if (prop.includes('email') || prop.includes('Email')) {
    return `user${index}@example.com`
  } else if (prop.includes('name') || prop.includes('Name') || prop.includes('姓名')) {
    return ['张三', '李四', '王五'][index - 1] || `示例${index}`
  } else if (prop.includes('status') || prop.includes('Status') || prop.includes('状态')) {
    return ['启用', '禁用', '待审核'][index - 1] || '示例状态'
  } else {
    return `示例数据${index}`
  }
}

// 默认模板（当没有表格列配置时使用）
const downloadDefaultTemplate = () => {
  const defaultData = [
    {
      '序号': '1',
      '名称': '示例数据1',
      '状态': '启用',
      '创建时间': '2024-01-01',
      '备注': '示例数据'
    },
    {
      '序号': '2',
      '名称': '示例数据2',
      '状态': '启用',
      '创建时间': '2024-01-02',
      '备注': '示例数据'
    },
    {
      '序号': '3',
      '名称': '示例数据3',
      '状态': '启用',
      '创建时间': '2024-01-03',
      '备注': '示例数据'
    }
  ]
  
  const ws = utils.json_to_sheet(defaultData)
  const wb = utils.book_new()
  utils.book_append_sheet(wb, ws, '数据导入模板')
  
  const fileName = '数据导入模板.xlsx'
  writeFileXLSX(wb, fileName)
  console.log('默认模板下载成功:', fileName)
}

// 处理文件上传
const handleFileChange = (file) => {
  const reader = new FileReader()
  reader.onload = (e) => {
    try {
      const data = new Uint8Array(e.target.result)
      const workbook = read(data, { type: 'array' })
      const sheetName = workbook.SheetNames[0]
      const worksheet = workbook.Sheets[sheetName]
      
      // 将Excel数据转换为JSON
      const jsonData = utils.sheet_to_json(worksheet, { header: 1 })
      
      if (jsonData.length === 0) {
        console.warn('Excel文件为空')
        return
      }
      
      // 处理数据
      processUploadedData(jsonData)
      
    } catch (error) {
      console.error('Excel文件解析失败:', error)
    }
  }
  reader.readAsArrayBuffer(file.raw)
}

// 处理上传的数据
const processUploadedData = (jsonData) => {
  if (jsonData.length < 2) {
    console.warn('Excel数据不足，至少需要表头和数据行')
    return
  }
  
  // 第一行作为表头
  const headers = jsonData[0]
  const dataRows = jsonData.slice(1)
  
  // 获取表格列配置
  const tableColumns = props.tableColumns || []
  
  if (tableColumns.length === 0) {
    console.warn('未找到表格列配置，无法匹配数据')
    return
  }
  
  // 创建列映射关系 - 根据label匹配
  const columnMapping = {}
  const matchedCols = []
  
  tableColumns.forEach(col => {
    if (col.prop && col.label) {
      // 在Excel表头中查找匹配的列
      const matchedIndex = headers.findIndex(header => 
        header && header.toString().trim() === col.label.trim()
      )
      
      if (matchedIndex !== -1) {
        columnMapping[col.prop] = matchedIndex
        matchedCols.push({
          prop: col.prop,
          label: col.label,
          width: col.width || 120
        })
      }
    }
  })
  
  if (matchedCols.length === 0) {
    console.warn('未找到匹配的列，请检查Excel表头是否与模板一致')
    return
  }
  
  // 提取匹配的数据
  const processedData = []
  dataRows.forEach((row, index) => {
    if (row && row.some(cell => cell !== undefined && cell !== null && cell !== '')) {
      const rowData = {}
      matchedCols.forEach(col => {
        const colIndex = columnMapping[col.prop]
        if (colIndex !== undefined && row[colIndex] !== undefined) {
          rowData[col.prop] = row[colIndex]
        }
      })
      
      // 只添加有数据的行
      if (Object.keys(rowData).length > 0) {
        processedData.push(rowData)
      }
    }
  })
  
  // 更新数据
  uploadedData.value = processedData
  matchedColumns.value = matchedCols
  
  console.log(`成功解析Excel数据: ${processedData.length} 条记录，匹配 ${matchedCols.length} 个列`)
}

// 确认导入数据
const confirmImport = () => {
  if (uploadedData.value.length === 0) {
    console.warn('没有可导入的数据')
    return
  }
  
  // 触发父组件的导入事件
  emit('import-data', uploadedData.value)
  
  // 清空上传数据
  clearUploadedData()
  
  // 关闭弹窗
  batchDialogVisible.value = false
  
  console.log('数据导入成功:', uploadedData.value.length, '条记录')
}

// 清空上传数据
const clearUploadedData = () => {
  uploadedData.value = []
  matchedColumns.value = []
  if (uploadRef.value) {
    uploadRef.value.clearFiles()
  }
}

const exportData = () => {
  emit('export')
  try {
    // 使用传入的数据，如果没有则使用示例数据
    const dataToExport = props.exportData.length > 0 ? props.exportData : [
      { 编号: 1, 名称: '示例数据1' },
      { 编号: 2, 名称: '示例数据2' },
      { 编号: 3, 名称: '示例数据3' }
    ]
    
    // 创建工作表
    const ws = utils.json_to_sheet(dataToExport)
    
    // 创建工作簿
    const wb = utils.book_new()
    utils.book_append_sheet(wb, ws, '数据导出')
    
    // 导出文件
    const fileName = `${props.exportFileName}.xlsx`
    writeFileXLSX(wb, fileName)
    
    console.log('数据导出成功:', fileName)
  } catch (error) {
    console.error('导出失败:', error)
  }
}

// 刷新当前页面
const onRefresh = () => {
  emit('refresh')
}
</script>

<style scoped>
.flex {
  display: flex;
  align-items: center;
}
.gap-2 {
  gap: 8px;
}

.batch-content {
  padding: 0;
}

.batch-tabs {
  margin-top: 0;
}

.tab-content {
  padding: 20px 0;
}

.tips-list {
  margin-bottom: 30px;
}

.tip-item {
  display: flex;
  align-items: flex-start;
  margin-bottom: 12px;
  line-height: 1.5;
}

.tip-number {
  color: #409eff;
  font-weight: 600;
  margin-right: 8px;
  min-width: 20px;
}

.tip-text {
  color: #333;
  font-size: 14px;
  flex: 1;
}

.button-group {
  display: flex;
  justify-content: center;
  gap: 16px;
  margin-top: 20px;
}

.download-btn {
  background-color: #f5f5f5;
  border-color: #d9d9d9;
  color: #333;
  min-width: 100px;
}

.upload-btn {
  min-width: 100px;
}

.export-content {
  display: flex;
  justify-content: center;
  align-items: center;
  min-height: 200px;
}

.export-btn {
  min-width: 120px;
  height: 40px;
  font-size: 16px;
}

/* 上传预览样式 */
.upload-preview {
  margin-top: 20px;
  padding: 15px;
  background-color: #f8f9fa;
  border-radius: 6px;
  border: 1px solid #e9ecef;
}

.upload-preview h4 {
  margin: 0 0 10px 0;
  color: #333;
  font-size: 14px;
  font-weight: 600;
}

.preview-note {
  margin-top: 10px;
  font-size: 12px;
  color: #666;
  text-align: center;
}

.preview-actions {
  margin-top: 15px;
  text-align: center;
}

.preview-actions .el-button {
  margin: 0 5px;
}

/* 标签页样式调整 */
:deep(.el-tabs__header) {
  margin: 0 0 20px 0;
}

:deep(.el-tabs__nav-wrap::after) {
  background-color: #e4e7ed;
}

:deep(.el-tabs__active-bar) {
  background-color: #409eff;
}

:deep(.el-tabs__item.is-active) {
  color: #409eff;
}

:deep(.el-tabs__item) {
  font-size: 14px;
  font-weight: 500;
}
</style>
