<template>
	<section class="logistics-container">
		<el-row :gutter="8">
			<el-col :span="10">
				<el-form-item label-width="0" class="no-label">
					<el-select
						v-model="localValue.company"
						filterable
						placeholder="请选择物流公司"
						style="width: 100%"
					>
						<el-option
							v-for="opt in companyOptions"
							:key="opt"
							:label="opt"
							:value="opt"
						/>
					</el-select>
				</el-form-item>
			</el-col>
			<el-col :span="14">
				<el-form-item label-width="0" class="no-label">
					<el-input
						v-model="localValue.trackingNo"
						placeholder="请输入物流单号"
						maxlength="64"
						clearable
					/>
				</el-form-item>
			</el-col>
		</el-row>
	</section>
</template>

<script setup lang="ts">
import { reactive, watch, toRefs, computed } from 'vue'

interface LogisticsInfo {
	company: string
	trackingNo: string
}

const props = defineProps<{
	modelValue: LogisticsInfo | undefined
	more?: Record<string, any>
}>()

const emit = defineEmits<{
	(event: 'update:modelValue', value: LogisticsInfo): void
}>()

const defaultValue: LogisticsInfo = { company: '', trackingNo: '' }
const localValue = reactive<LogisticsInfo>({ ...(props.modelValue ?? defaultValue) })

// 常见物流公司选项；与历史用法保持一致场景可在父级传参扩展
const companyOptions = computed<string[]>(() => [
	'顺丰速运',
	'中通快递',
	'圆通速递',
	'申通快递',
	'韵达快递',
	'邮政快递包裹',
	'京东快递',
	'德邦快递'
])

// 外部值变化时同步本地
watch(
	() => props.modelValue,
	(val) => {
		Object.assign(localValue, val ?? defaultValue)
	},
	{ deep: true }
)

// 本地变化时抛出更新
watch(
	() => ({ ...localValue }),
	(val) => emit('update:modelValue', val as LogisticsInfo),
	{ deep: true }
)

// 预留：根据供应商联动默认公司或编号前缀等
watch(
	() => props.more,
	(more) => {
		if (!more) return
		// 示例：当存在供应商默认承运商时回填
		if (more.defaultCarrier && !localValue.company) {
			localValue.company = more.defaultCarrier
		}
		// 示例：当存在供应商编号前缀时自动补全
		if (more.snPrefix && localValue.trackingNo?.startsWith?.(more.snPrefix) === false) {
			// 仅在未填写或未包含前缀时提示性预填
			if (!localValue.trackingNo) {
				localValue.trackingNo = `${more.snPrefix}`
			}
		}
	},
	{ deep: true, immediate: true }
)
</script>

<style scoped>
.no-label :deep(.el-form-item__content) {
	margin-left: 0 !important;
}
</style>


