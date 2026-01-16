<!-- filepath: src/components/PlanGenerator.vue -->
<template>
  <div>
    <h2>AI智能训练计划</h2>
    <form @submit.prevent="generateAIPlan">
      <input v-model="username" placeholder="用户名" required disabled />
      <button type="submit" :disabled="loading">AI生成训练计划</button>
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
import { ref, onMounted } from 'vue'
import { useUserStore } from '@/store/userStore'

const userStore = useUserStore()
const username = ref('')
const plan = ref([])
const msg = ref('')
const loading = ref(false)

onMounted(() => {
  username.value = userStore.username
})

const generateAIPlan = async () => {
  msg.value = ''
  plan.value = []
  loading.value = true
  try {
    // 获取用户信息
    const userRes = await fetch(`http://localhost:8080/api/user/${username.value}`, {
      headers: { 'Authorization': userStore.token }
    })
    const userInfo = await userRes.json()
    // 获取题库
    const problemsRes = await fetch('http://localhost:8080/api/problems', {
      headers: { 'Authorization': userStore.token }
    })
    const allProblems = await problemsRes.json()
    // 过滤未做过的题目
    const solvedSet = new Set(userInfo.solvedProblems || [])
    const unsolvedProblems = allProblems.filter(p => !solvedSet.has(p.contestId + p.index))
    // 只取前20道题
    const problemsForAI = unsolvedProblems.slice(0, 20)

    // 构造AI请求参数，严格按AIPlanHelper.cpp格式
    const aiParams = {
      username: userInfo.username,
      rating: userInfo.rating,
      solved_problems: userInfo.solvedProblems || [],
      target: '30天内提升算法能力',
      daily_time: 2,
      problems: problemsForAI.map(p => ({
        contestId: p.contestId,
        index: p.index,
        name: p.name,
        rating: p.rating,
        tags: p.tags
      }))
    }

    const res = await fetch('http://localhost:8080/api/plan/generate', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
        'Authorization': userStore.token
      },
      body: JSON.stringify(aiParams)
    })
    const data = await res.json()
    if (data.status === 'ok' && Array.isArray(data.plan)) {
      plan.value = data.plan
      msg.value = 'AI智能训练计划生成成功！'
    } else if (data.status === 'fail') {
      msg.value = data.message || 'AI智能训练计划生成失败'
    } else {
      msg.value = '未知返回'
    }
  } catch (e) {
    msg.value = '网络或服务器错误'
  } finally {
    loading.value = false
  }
}
</script>