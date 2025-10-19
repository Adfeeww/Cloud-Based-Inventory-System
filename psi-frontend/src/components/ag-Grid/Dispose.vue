<template>
    <!-- 字段配置组件 -->
    <div class="dispose">
		<!-- 配置按钮 -->
		<i class="ico el-icon-s-tools" @click="dialog=true"></i>
		<!-- 字段配置弹窗 -->
		<el-dialog v-model:visible="dialog" class="disposeTable" title="字段配置" width="390px" :append-to-body="true" v-madeDialog>
			<transition name="el-fade-in">
				<template v-if="dialog">
					<!-- 字段配置表格 -->
					<el-table :data="list" row-key="key" size="small" border>
					    <el-table-column prop="name" label="名称" align="center"></el-table-column>
						<el-table-column label="显示" align="center" width="120px">
							<template #default="{ row }">
								<!-- 显示/隐藏开关 -->
								<el-switch v-model="row.show" @change="(val)=>{hideChange(row.key,val)}"></el-switch>
							</template>
						</el-table-column>
					</el-table>
				</template>
			</transition>
		</el-dialog>
	</div>
</template>
<script setup>
	/**
	 * 字段配置组件 (Vue 3 Composition API)
	 * 功能：为 ag-Grid 表格提供字段显示/隐藏配置功能
	 * 特性：
	 * - 支持字段显示/隐藏切换
	 * - 配置持久化存储（localStorage）
	 * - 自动检测配置变更并恢复默认
	 * - 仅处理标记为 dispose=true 的字段
	 */
	import { ref, nextTick } from 'vue'
	import { ElMessage } from 'element-plus'

	// 组件属性定义
	const props = defineProps({ 
		params: { type: Object, required: true } // ag-Grid 传入的参数
	})

	// 响应式数据
	const dialog = ref(false) // 弹窗显示状态
	const list = ref([])      // 字段配置列表

	/**
	 * 初始化字段配置
	 * 从列定义中提取可配置字段，并加载本地存储的配置
	 */
	function init(){
		// 从列定义中提取可配置字段
		props.params.columnApi.columnController.columnDefs.forEach(item=>{
			if(item.dispose===true){
				list.value.push({name:item.headerName,key:item.field,show:!item.hide});
			}
		})
		
		// 尝试加载本地存储的配置
		let storage = localStorage.getItem(props.params.dispose.key);
		if(storage){
			storage=JSON.parse(storage);
			const lib = typeof window !== 'undefined' ? window.$lib : undefined
			const keys = (arr)=>arr.map(i=>i.key)
			
			// 检查配置是否与当前字段匹配
			const distinct = lib && lib.distinct && lib.arrayColumn
				? lib.distinct(lib.arrayColumn(list.value,'key').concat(lib.arrayColumn(storage,'key')))
				: Array.from(new Set(keys(list.value).concat(keys(storage))))
			
			if(distinct.length==list.value.length){
				// 配置匹配，使用存储的配置
				list.value=storage;
			}else{
				// 配置不匹配，清除存储并恢复默认
				localStorage.removeItem(props.params.dispose.key);
				ElMessage({ type: 'success', message: '数据表格配置改变,恢复默认配置!' });
			}
		}
		
		// 应用字段显示/隐藏配置
		list.value.forEach(item=>{
			props.params.columnApi.setColumnVisible(item.key,item.show);
		});
	}

	/**
	 * 保存配置到本地存储
	 */
	function writeStorage(){
		localStorage.setItem(props.params.dispose.key,JSON.stringify(list.value));
	}
	
	/**
	 * 字段显示/隐藏状态变更处理
	 * @param {string} key - 字段键名
	 * @param {boolean} val - 显示状态
	 */
	function hideChange(key,val){
		props.params.columnApi.setColumnVisible(key,val)
		writeStorage();
	}

	// 组件挂载后初始化
	nextTick(()=>{ init() })
</script>
<style scoped>
	/* 组件容器样式 */
	.dispose{
		width: 100%;
	}
	/* 配置按钮样式 */
	.ico{
		display: block;
		text-align: center;
	}
</style>