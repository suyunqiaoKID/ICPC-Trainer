<!-- filepath: src/views/Plan.vue -->
<template>
  <el-card>
    <h2>生成训练计划</h2>
    <el-form @submit.prevent="generatePlan" label-width="80px">
      <el-form-item label="用户名">
        <el-input v-model="name" placeholder="请输入用户名" required :disabled="true" />
      </el-form-item>
      <el-form-item>
        <el-button type="primary" @click="generatePlan" :disabled="!name">生成计划</el-button>
      </el-form-item>
    </el-form>
    <el-alert v-if="msg" :title="msg" type="info" show-icon style="margin-bottom: 1rem;" />
    <el-table v-if="plan.length" :data="plan" style="width: 100%; margin-top: 1rem;">
      <el-table-column label="题号" width="120">
        <template #default="scope">
          <span>{{ scope.row.contestId }}{{ scope.row.index }}</span>
        </template>
      </el-table-column>
      <el-table-column prop="name" label="题目">
        <template #default="scope">
          <a
            :href="getCfUrl(scope.row)"
            target="_blank"
            style="color: #409EFF; text-decoration: underline;"
          >
            {{ scope.row.name }}
          </a>
        </template>
      </el-table-column>
      <el-table-column prop="rating" label="难度" width="80" />
      <el-table-column prop="tags" label="标签">
        <template #default="scope">
          <el-tag v-for="tag in scope.row.tags" :key="tag" size="small" style="margin-right: 4px;">{{ tag }}</el-tag>
        </template>
      </el-table-column>
    </el-table>
  </el-card>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { useUserStore } from '@/store/userStore'
import { useRouter } from 'vue-router'
import { request } from '@/utils/request'

const userStore = useUserStore()
const name = ref('')
const plan = ref([])
const msg = ref('')
const router = useRouter()

onMounted(() => {
  if (!userStore.isLoggedIn) {
    router.push('/login')
  } else {
    name.value = userStore.username
  }
})

const getCfUrl = (row) => {
  return `https://codeforces.com/contest/${row.contestId}/problem/${row.index}`
}

const generatePlan = async () => {
  msg.value = ''
  plan.value = []
  const res = await request('http://localhost:8080/api/plan/generate', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ name: name.value })
  })
  const data = await res.json()
  if (Array.isArray(data)) {
    plan.value = data
    msg.value = '训练计划生成成功！'
  } else if (data.status === 'fail') {
    msg.value = data.message || '生成失败'
  } else {
    msg.value = '未知返回'
  }
}
</script>