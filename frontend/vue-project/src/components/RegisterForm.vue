<!-- filepath: src/components/RegisterForm.vue -->
<template>
  <div>
    <h2>注册</h2>
    <form @submit.prevent="register">
      <input v-model="name" placeholder="用户名" required />
      <input v-model="password" type="password" placeholder="密码" required />
      <button type="submit">注册</button>
    </form>
    <div v-if="msg">{{ msg }}</div>
  </div>
</template>

<script setup>
import { ref } from 'vue'
const name = ref('')
const password = ref('')
const msg = ref('')

const register = async () => {
  msg.value = ''
  const res = await fetch('http://localhost:8080/api/user', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ name: name.value, password: password.value })
  })
  const data = await res.json()
  msg.value = data.status === 'ok' ? '注册成功！' : '注册失败，用户名已存在'
}
</script>