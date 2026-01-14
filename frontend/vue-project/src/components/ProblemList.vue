<!-- filepath: src/components/ProblemList.vue -->
<template>
  <div>
    <h2>题库列表</h2>
    <button @click="fetchProblems">刷新题库</button>
    <div v-if="loading">加载中...</div>
    <div v-if="error" style="color:red">{{ error }}</div>
    <ul v-if="problems.length">
      <li v-for="p in problems" :key="p.contestId + p.index">
        <strong>{{ p.name }}</strong>
        <span>（Rating: {{ p.rating }}）</span>
        <span> [{{ p.tags.join(', ') }}]</span>
      </li>
    </ul>
    <div v-else-if="!loading">暂无题目</div>
  </div>
</template>

<script setup>
import { ref } from 'vue'
const problems = ref([])
const loading = ref(false)
const error = ref('')

const fetchProblems = async () => {
  loading.value = true
  error.value = ''
  try {
    const res = await fetch('http://localhost:8080/api/problems')
    const data = await res.json()
    problems.value = data
  } catch (e) {
    error.value = '获取题库失败'
  }
  loading.value = false
}

// 页面加载时自动获取
fetchProblems()
</script>