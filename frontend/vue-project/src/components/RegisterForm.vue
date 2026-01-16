<!-- filepath: src/components/RegisterForm.vue -->
<template>
  <div>
    <h2>注册</h2>
    <form @submit.prevent="register">
      <input v-model="username" placeholder="用户名" required />
      <input v-model="password" type="password" placeholder="密码" required />
      <button type="submit">注册</button>
    </form>
    <div v-if="msg">{{ msg }}</div>
  </div>
</template>

<script setup>
import { ref } from 'vue'
const username = ref('')
const password = ref('')
const msg = ref('')

console.log('提交注册', { username: username.value, password: password.value })

const register = async () => {
  msg.value = ''
  try {
    const res = await fetch('http://127.0.0.1:8080/api/user', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: username.value, password: password.value })
    })
    const data = await res.json()
    msg.value = data.status === 'ok' ? '注册成功！' : '注册失败，用户名已存在'
  } catch (e) {
    msg.value = '注册请求失败，请检查网络或后端服务'
  }
}
</script>