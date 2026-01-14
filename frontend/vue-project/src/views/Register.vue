<!-- filepath: frontend/vue-project/src/views/Register.vue -->
<template>
  <div class="register-container">
    <el-card class="register-card">
      <h2>注册账号</h2>
      <el-form :model="form" :rules="rules" ref="registerForm" label-width="80px">
        <el-form-item label="用户名" prop="username">
          <el-input v-model="form.username" autocomplete="off" />
        </el-form-item>
        <el-form-item label="密码" prop="password">
          <el-input v-model="form.password" type="password" autocomplete="off" />
        </el-form-item>
        <el-form-item label="确认密码" prop="confirmPassword">
          <el-input v-model="form.confirmPassword" type="password" autocomplete="off" />
        </el-form-item>
        <el-form-item>
          <el-button type="primary" @click="onRegister" :loading="loading">注册</el-button>
          <el-button @click="goLogin" type="text">已有账号？去登录</el-button>
        </el-form-item>
      </el-form>
    </el-card>
  </div>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { useRouter } from 'vue-router'
import { ElMessage } from 'element-plus'
import { register } from '@/utils/request'
import { useUserStore } from '@/store/userStore'

const router = useRouter()
const userStore = useUserStore()
const form = ref({
  username: '',
  password: '',
  confirmPassword: ''
})
const loading = ref(false)
const registerForm = ref(null)

const rules = {
  username: [
    { required: true, message: '请输入用户名', trigger: 'blur' },
    { min: 3, max: 16, message: '用户名长度3-16位', trigger: 'blur' }
  ],
  password: [
    { required: true, message: '请输入密码', trigger: 'blur' },
    { min: 6, max: 32, message: '密码长度6-32位', trigger: 'blur' }
  ],
  confirmPassword: [
    { required: true, message: '请确认密码', trigger: 'blur' },
    { validator: (rule, value, callback) => {
        if (value !== form.value.password) {
          callback(new Error('两次输入的密码不一致'))
        } else {
          callback()
        }
      }, trigger: 'blur'
    }
  ]
}

onMounted(() => {
  // 已登录则自动跳转到首页
  if (userStore.isLoggedIn) {
    router.replace({ name: 'Home' })
  }
})

const onRegister = () => {
  registerForm.value.validate(async valid => {
    if (!valid) return
    loading.value = true
    try {
      const res = await register(form.value.username, form.value.password)
      if (res.code === 0) {
        ElMessage.success('注册成功，请登录')
        router.push({ name: 'Login' })
      } else {
        ElMessage.error(res.msg || '注册失败')
      }
    } catch (e) {
      ElMessage.error('注册请求失败')
    } finally {
      loading.value = false
    }
  })
}

const goLogin = () => {
  router.push({ name: 'Login' })
}
</script>

<style scoped>
.register-container {
  display: flex;
  justify-content: center;
  align-items: center;
  height: 80vh;
}
.register-card {
  width: 400px;
  padding: 32px 24px 24px 24px;
}
</style>