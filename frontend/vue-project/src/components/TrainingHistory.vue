<!-- filepath: src/components/TrainingHistory.vue -->
<template>
  <div>
    <h2>训练历史</h2>
    <form @submit.prevent="fetchHistory">
      <input v-model="name" placeholder="用户名" required />
      <button type="submit">查询历史</button>
    </form>
    <ul v-if="history.length">
      <li v-for="(item, idx) in history" :key="idx">{{ item }}</li>
    </ul>
    <div v-else-if="queried">暂无训练记录</div>
    <hr />
    <h3>上报做题</h3>
    <form @submit.prevent="reportSolve">
      <input v-model="name" placeholder="用户名" required />
      <input v-model="problemId" placeholder="题号（如 702A）" required />
      <button type="submit">上报完成</button>
    </form>
    <div v-if="msg">{{ msg }}</div>
  </div>
</template>

<script setup>
import { ref } from 'vue'
const name = ref('')
const problemId = ref('')
const history = ref([])
const msg = ref('')
const queried = ref(false)

const fetchHistory = async () => {
  msg.value = ''
  history.value = []
  queried.value = false
  const res = await fetch(`http://localhost:8080/api/user/${name.value}`)
  const data = await res.json()
  if (data.status === 'ok' && Array.isArray(data.trainingHistory)) {
    history.value = data.trainingHistory
    queried.value = true
  } else {
    msg.value = data.message || '查询失败'
  }
}

const reportSolve = async () => {
  msg.value = ''
  const res = await fetch('http://localhost:8080/api/user/solve', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ name: name.value, problemId: problemId.value })
  })
  const data = await res.json()
  msg.value = data.status === 'ok' ? '上报成功！' : (data.message || '上报失败')
}
</script>