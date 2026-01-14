<!-- filepath: src/components/PlanGenerator.vue -->
<template>
  <div>
    <h2>生成训练计划</h2>
    <form @submit.prevent="generatePlan">
      <input v-model="name" placeholder="用户名" required />
      <!-- 可根据后端API添加更多参数 -->
      <button type="submit">生成</button>
    </form>
    <div v-if="msg">{{ msg }}</div>
    <ul v-if="plan.length">
      <li v-for="p in plan" :key="p.contestId + p.index">
        <strong>{{ p.name }}</strong>
        <span>（Rating: {{ p.rating }}）</span>
        <span> [{{ p.tags.join(', ') }}]</span>
      </li>
    </ul>
  </div>
</template>

<script setup>
import { ref } from 'vue'
const name = ref('')
const plan = ref([])
const msg = ref('')

const generatePlan = async () => {
  msg.value = ''
  plan.value = []
  const res = await fetch('http://localhost:8080/api/plan/generate', {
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