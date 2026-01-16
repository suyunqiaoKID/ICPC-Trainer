<!-- filepath: src/views/Register.vue -->
<template>
  <div class="register-bg">
    <el-card class="register-card" shadow="hover">
      <h2>注册账号</h2>
      <el-form :model="form" :rules="rules" ref="registerForm" label-width="80px">
        <el-form-item label="用户名" prop="username">
          <el-input v-model="form.username" autocomplete="off" size="large" />
        </el-form-item>
        <el-form-item label="密码" prop="password">
          <el-input v-model="form.password" type="password" autocomplete="off" size="large" />
        </el-form-item>
        <el-form-item label="确认密码" prop="confirmPassword">
          <el-input v-model="form.confirmPassword" type="password" autocomplete="off" size="large" />
        </el-form-item>
        <el-form-item>
          <el-button type="primary" @click="onRegister" :loading="loading" size="large" style="width:100%;">注册</el-button>
        </el-form-item>
        <el-form-item>
          <el-button @click="goLogin" type="text" style="width:100%;">已有账号？去登录</el-button>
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
      if (res.status == "ok") {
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
.register-bg {
  min-height: 100vh;
  background: linear-gradient(135deg, #e3f0ff 60%, #f8fbff 100%);
  display: flex;
  align-items: center;
  justify-content: center;
}
.register-card {
  width: 420px;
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