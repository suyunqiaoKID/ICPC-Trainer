<!-- filepath: src/components/LoginForm.vue -->
<template>
  <div>
    <h2>登录</h2>
    <form @submit.prevent="login">
      <input v-model="name" placeholder="用户名" required />
      <input v-model="password" type="password" placeholder="密码" required />
      <button type="submit">登录</button>
    </form>
    <div v-if="msg">{{ msg }}</div>
  </div>
</template>

<script setup>
import { ref } from 'vue'
const name = ref('')
const password = ref('')
const msg = ref('')

const login = async () => {
  msg.value = ''
  const res = await fetch('http://localhost:8080/api/login', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ name: name.value, password: password.value })
  })
  const data = await res.json()
  msg.value = data.status === 'ok' ? '登录成功！Token: ' + data.token : (data.message || '登录失败')
}
</script>