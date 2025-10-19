<!-- 主按钮组件 -->
<template>
  <div class="flex gap-2 justify-end">
    <el-button v-if="showAdd" type="primary" @click="openAddDialog">新增</el-button>

    <el-button v-if="showBatch" type="warning" @click="onBatch">批量</el-button>

    <el-button v-if="showRefresh" type="info" @click="onRefresh">刷新</el-button>

    <!-- 新增弹窗 -->
    <AddDialog v-model:visible="addDialogVisible" />
  </div>
</template>

<script setup>
import { ref } from 'vue'
import AddDialog from './AddDialog.vue'

// 接收父组件传入的按钮显示控制
const props = defineProps({
  showAdd: { type: Boolean, default: true },
  showBatch: { type: Boolean, default: true },
  showRefresh: { type: Boolean, default: true }
})

// 控制弹窗
const addDialogVisible = ref(false)

const openAddDialog = () => {
  addDialogVisible.value = true
}

// 批量功能占位
const onBatch = () => {
  console.log('批量操作功能')
}

// 刷新当前页面
const onRefresh = () => {
  window.location.reload()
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
</style>
