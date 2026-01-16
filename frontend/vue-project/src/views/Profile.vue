<!-- filepath: src/views/Profile.vue -->
<template>
  <el-card class="profile-card" shadow="hover">
    <h2>个人中心</h2>
    <el-form @submit.prevent="fetchInfo" label-width="80px" class="profile-form">
      <el-form-item label="用户名">
        <el-input v-model="name" placeholder="请输入用户名" required :disabled="true" size="large" />
      </el-form-item>
      <el-form-item>
        <el-button type="primary" @click="fetchInfo" :loading="loading" :disabled="loading" size="large">查询信息</el-button>
      </el-form-item>
    </el-form>
    <el-alert v-if="msg" :title="msg" type="info" show-icon style="margin-bottom: 1rem;" />
    <div v-if="loading" class="profile-loading">
      <el-icon><i class="el-icon-loading"></i></el-icon> 加载中...
    </div>
    <div v-if="user && !loading">
      <el-descriptions title="用户信息" :column="1" border>
        <el-descriptions-item label="用户名">{{ user.name }}</el-descriptions-item>
        <el-descriptions-item label="ICPC Trainer Rating">{{ user.rating ?? '暂无' }}</el-descriptions-item>
        <el-descriptions-item label="Codeforces Rating">
          <span v-if="cfRating !== null">{{ cfRating }}</span>
          <span v-else style="color:#888;">暂无</span>
        </el-descriptions-item>
        <el-descriptions-item label="已做题数">{{ user.solvedProblems?.length || 0 }}</el-descriptions-item>
      </el-descriptions>
      <h3 style="margin-top:1.5rem;">训练历史</h3>
      <el-table :data="user.trainingHistory || []" style="width: 100%;" height="300" border class="profile-table">
        <el-table-column label="记录">
          <template #default="scope">
            <span class="cf-id">{{ scope.row }}</span>
          </template>
        </el-table-column>
      </el-table>
    </div>
  </el-card>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { useUserStore } from '@/store/userStore'
import { useRouter } from 'vue-router'
import { request } from '@/utils/request'

const userStore = useUserStore()
const name = ref('')
const user = ref(null)
const msg = ref('')
const loading = ref(false)
const cfRating = ref(null)
const router = useRouter()

onMounted(() => {
  if (!userStore.isLoggedIn) {
    router.push('/login')
  } else {
    name.value = userStore.username
    fetchInfo()
  }
})

const fetchInfo = async () => {
  msg.value = ''
  user.value = null
  loading.value = true
  cfRating.value = null
  try {
    const res = await request(`http://localhost:8080/api/user/${name.value}`)
    const data = await res.json()
    if (data.status === 'ok') {
      user.value = data
      msg.value = '查询成功'
      // 获取Codeforces Rating
      fetchCfRating(name.value)
    } else {
      msg.value = data.message || '查询失败'
    }
  } catch (e) {
    msg.value = '网络错误，查询失败'
  }
  loading.value = false
}

const fetchCfRating = async (handle) => {
  try {
    const res = await request(`http://localhost:8080/api/codeforces/rating/${handle}`)
    const data = await res.json()
    if (data.status === 'ok' && typeof data.rating === 'number' && data.rating > 0) {
      cfRating.value = data.rating
    } else {
      cfRating.value = null
    }
  } catch (e) {
    cfRating.value = null
  }
}
</script>

<style scoped>
.profile-card {
  max-width: 700px;
  margin: 32px auto 0 auto;
  padding: 32px 32px 24px 32px;
}
.profile-form {
  margin-bottom: 16px;
}
.profile-loading {
  text-align: center;
  margin: 1rem;
  color: #409EFF;
  font-size: 18px;
}
.cf-id {
  font-family: 'Consolas', monospace;
  color: #666;
}
</style>