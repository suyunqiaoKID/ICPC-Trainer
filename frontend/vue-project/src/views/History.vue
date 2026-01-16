<!-- filepath: src/views/History.vue -->
<template>
  <el-card class="history-card" shadow="hover">
    <h2>训练历史上报</h2>
    <el-form @submit.prevent="reportSolve" label-width="80px" class="history-form">
      <el-form-item label="用户名">
        <el-input v-model="name" :disabled="true" size="large" />
      </el-form-item>
      <el-form-item
        label="题号"
        :error="problemId && !validProblemId ? '格式应为 contestId+index，如 702A' : ''"
      >
        <el-input
          v-model="problemId"
          placeholder="如 702A"
          required
          @keyup.enter="reportSolve"
          :disabled="loading"
          size="large"
        />
      </el-form-item>
      <el-form-item>
        <el-button
          type="primary"
          @click="reportSolve"
          :disabled="!problemId || !validProblemId || loading"
          :loading="loading"
          size="large"
        >上报完成</el-button>
      </el-form-item>
    </el-form>
    <el-alert
      v-if="msg"
      :title="msg"
      :type="msgType"
      show-icon
      style="margin-bottom: 1rem;"
      :closable="false"
    />

    <h3 style="margin-top:2rem;">我的训练历史</h3>
    <el-table
      :data="history"
      style="width: 100%;"
      height="300"
      v-if="history.length"
      border
      class="history-table"
    >
      <el-table-column label="题号">
        <template #default="scope">
          <span class="cf-id">{{ scope.row }}</span>
        </template>
      </el-table-column>
    </el-table>
    <div v-else class="history-empty">暂无训练历史</div>
  </el-card>
</template>

<script setup>
import { ref, onMounted, computed } from 'vue'
import { useUserStore } from '@/store/userStore'
import { useRouter } from 'vue-router'
import { request } from '@/utils/request'

const userStore = useUserStore()
const name = ref('')
const problemId = ref('')
const msg = ref('')
const msgType = ref('info')
const loading = ref(false)
const history = ref([])
const router = useRouter()

// 题号格式校验：contestId+index，如 702A、1743C
const validProblemId = computed(() => /^[0-9]+[A-Za-z][0-9A-Za-z]*$/.test(problemId.value))

onMounted(() => {
  if (!userStore.isLoggedIn) {
    router.push('/login')
  } else {
    name.value = userStore.username
    fetchHistory()
  }
})

const fetchHistory = async () => {
  history.value = []
  try {
    const res = await request(`http://localhost:8080/api/user/${name.value}`)
    const data = await res.json()
    if (data.status === 'ok' && Array.isArray(data.trainingHistory)) {
      history.value = data.trainingHistory
    }
  } catch (e) {
    // 忽略错误
  }
}

const reportSolve = async () => {
  if (!problemId.value || !validProblemId.value || loading.value) return
  msg.value = ''
  msgType.value = 'info'
  loading.value = true
  try {
    const res = await request('http://localhost:8080/api/user/solve', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ name: name.value, problemId: problemId.value })
    })
    const data = await res.json()
    if (data.status === 'ok') {
      msg.value = '上报成功！'
      msgType.value = 'success'
      problemId.value = ''
      fetchHistory()
    } else {
      msg.value = data.message || '上报失败'
      msgType.value = 'error'
    }
  } catch (e) {
    msg.value = '网络错误，无法上报'
    msgType.value = 'error'
  }
  loading.value = false
}
</script>

<style scoped>
.history-card {
  max-width: 700px;
  margin: 32px auto 0 auto;
  padding: 32px 32px 24px 32px;
}
.history-form {
  margin-bottom: 16px;
}
.history-empty {
  color: #888;
  margin-top: 1rem;
  text-align: center;
}
.cf-id {
  font-family: 'Consolas', monospace;
  color: #666;
}
</style>