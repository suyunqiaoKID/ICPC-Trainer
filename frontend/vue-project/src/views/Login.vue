<!-- filepath: src/views/Login.vue -->
<template>
  <div class="login-bg">
    <el-card class="login-card" shadow="hover">
      <h2>登录账号</h2>
      <el-form @submit.prevent="login">
        <el-form-item>
          <el-input v-model="name" placeholder="用户名" size="large" clearable />
        </el-form-item>
        <el-form-item>
          <el-input v-model="password" type="password" placeholder="密码" size="large" clearable />
        </el-form-item>
        <el-form-item>
          <el-button type="primary" @click="login" size="large" style="width:100%;">登录</el-button>
        </el-form-item>
      </el-form>
      <el-alert v-if="msg" :title="msg" type="info" show-icon style="margin-top: 8px;" />
    </el-card>
  </div>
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

<style scoped>
.login-bg {
  min-height: 100vh;
  background: linear-gradient(135deg, #e3f0ff 60%, #f8fbff 100%);
  display: flex;
  align-items: center;
  justify-content: center;
}
.login-card {
  width: 380px;
  padding: 32px 28px 24px 28px;
  border-radius: 16px;
  box-shadow: 0 4px 32px 0 #b3d8ff33;
}
h2 {
  text-align: center;
  margin-bottom: 24px;
  color: #409EFF;
  font-weight: bold;
  letter-spacing: 1px;
}
</style>