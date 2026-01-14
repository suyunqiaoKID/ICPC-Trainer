<!-- filepath: src/views/Login.vue -->
<template>
  <el-card>
    <h2>登录</h2>
    <el-form @submit.prevent="login">
      <el-form-item>
        <el-input v-model="name" placeholder="用户名" required />
      </el-form-item>
      <el-form-item>
        <el-input v-model="password" type="password" placeholder="密码" required />
      </el-form-item>
      <el-form-item>
        <el-button type="primary" @click="login">登录</el-button>
      </el-form-item>
    </el-form>
    <el-alert v-if="msg" :title="msg" type="info" show-icon />
  </el-card>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { useUserStore } from '@/store/userStore'
import { useRouter } from 'vue-router'
import { request } from '@/utils/request'

const name = ref('')
const password = ref('')
const msg = ref('')
const router = useRouter()
const userStore = useUserStore()

onMounted(() => {
  if (userStore.isLoggedIn) {
    router.replace('/') // 已登录直接跳转
  }
})

const login = async () => {
  msg.value = ''
  const res = await request('http://localhost:8080/api/login', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ name: name.value, password: password.value })
  })
  const data = await res.json()
  if (data.status === 'ok') {
    userStore.setUserInfo(data.token, name.value)
    msg.value = '登录成功！'
    setTimeout(() => { router.push('/') }, 800)
  } else {
    msg.value = data.message || '登录失败'
  }
}
</script>