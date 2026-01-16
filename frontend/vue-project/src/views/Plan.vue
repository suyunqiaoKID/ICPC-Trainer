<!-- filepath: src/views/Plan.vue -->
<template>
  <el-card class="plan-card" shadow="hover">
    <h2>AI智能训练计划</h2>
    <el-form label-width="80px" class="plan-form">
      <el-form-item label="用户名">
        <el-input v-model="username" placeholder="请输入用户名" required :disabled="true" size="large" />
      </el-form-item>
      <el-form-item>
        <el-button
          type="success"
          @click="onGenerateAIPlan"
          :disabled="!username || aiLoading"
          :loading="aiLoading"
          size="large"
        >
          AI生成训练计划
        </el-button>
        <el-button
          type="primary"
          @click="onSavePlan"
          :disabled="!plan.length || aiLoading"
          size="large"
        >
          保存计划
        </el-button>
        <el-button
          type="danger"
          @click="onDeletePlan"
          :disabled="!plan.length || aiLoading"
          size="large"
        >
          删除计划
        </el-button>
      </el-form-item>
    </el-form>
    <el-alert v-if="msg" :title="msg" type="success" show-icon style="margin: 1rem 0;" />
    <el-table
      v-if="plan.length"
      :data="plan"
      style="width: 100%; margin-top: 1rem;"
      border
      class="plan-table"
    >
      <el-table-column prop="day" label="天数" width="80" />
      <el-table-column label="题目列表">
        <template #default="scope">
          <div v-for="p in scope.row.problems" :key="p.id" style="margin-bottom: 8px;">
            <a
              :href="getCfUrl(p)"
              target="_blank"
              rel="noopener"
              style="font-weight: bold; color: #409EFF;"
            >{{ p.name }}</a>
            <span>（ID: {{ p.id }}，Rating: {{ p.rating }}）</span>
            <span> [{{ p.tags.join(', ') }}]</span>
            <el-tag
              :type="isSolved(p) ? 'success' : 'info'"
              size="small"
              style="margin-left: 8px;"
            >
              {{ isSolved(p) ? '已完成' : '未完成' }}
            </el-tag>
          </div>
        </template>
      </el-table-column>
    </el-table>
  </el-card>
</template>

<script setup>
import { ref, onMounted } from 'vue'
import { useUserStore } from '@/store/userStore'
import { useRouter } from 'vue-router'

const userStore = useUserStore()
const username = ref('')
const plan = ref([])
const msg = ref('')
const aiLoading = ref(false)
const solvedProblems = ref([])
const router = useRouter()

// 获取Codeforces题目链接
const getCfUrl = (p) => {
  // 支持 contestId/index 或 id 解析
  if (p.contestId && p.index) {
    return `https://codeforces.com/contest/${p.contestId}/problem/${p.index}`
  }
  // 兼容某些AI返回只带id的情况
  if (p.id) {
    // 尝试从id中分离contestId和index
    const match = p.id.match(/^(\d+)([A-Z]\d*)$/i)
    if (match) {
      return `https://codeforces.com/contest/${match[1]}/problem/${match[2]}`
    }
  }
  return '#'
}

// 判断题目是否已完成
const isSolved = (p) => {
  return solvedProblems.value.includes(p.id) ||
    solvedProblems.value.includes((p.contestId || '') + (p.index || ''))
}

// 获取已保存计划
const fetchSavedPlan = async () => {
  try {
    const res = await fetch(`http://localhost:8080/api/plan/saved/${username.value}`, {
      headers: { 'Authorization': userStore.token }
    })
    const data = await res.json()
    if (data.status === 'ok' && Array.isArray(data.plan)) {
      plan.value = data.plan
      msg.value = '已加载已保存的训练计划'
    }
  } catch {}
}

onMounted(async () => {
  if (!userStore.isLoggedIn) {
    router.push('/login')
  } else {
    username.value = userStore.username
    // 获取用户信息
    try {
      const userRes = await fetch(`http://localhost:8080/api/user/${username.value}`, {
        headers: { 'Authorization': userStore.token }
      })
      const userInfo = await userRes.json()
      solvedProblems.value = userInfo.solvedProblems || []
    } catch {}
    // 获取已保存计划
    await fetchSavedPlan()
  }
})

const onGenerateAIPlan = async () => {
  aiLoading.value = true
  msg.value = ''
  plan.value = []
  try {
    // 获取用户信息
    const userRes = await fetch(`http://localhost:8080/api/user/${username.value}`, {
      headers: { 'Authorization': userStore.token }
    })
    const userInfo = await userRes.json()
    solvedProblems.value = userInfo.solvedProblems || []

    // 构造AI请求参数
    const aiParams = {
      username: userInfo.username,
      rating: userInfo.rating,
      solved_problems: userInfo.solvedProblems || [],
      target: '30天内提升算法能力',
      daily_time: 2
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
    // 解析嵌套JSON
    let planObj = null
    if (typeof data.plan === 'string') {
      const start = data.plan.indexOf('{')
      const end = data.plan.lastIndexOf('}')
      if (start !== -1 && end !== -1) {
        const jsonStr = data.plan.substring(start, end + 1)
        try {
          planObj = JSON.parse(jsonStr)
        } catch (e) {
          msg.value = 'AI返回内容解析失败'
          aiLoading.value = false
          return
        }
      }
    } else if (typeof data.plan === 'object') {
      planObj = data.plan
    }

    if (data.status === 'ok' && planObj && Array.isArray(planObj.plan)) {
      plan.value = planObj.plan
      msg.value = planObj.summary || 'AI智能训练计划生成成功！'
    } else if (data.status === 'fail') {
      msg.value = data.message || 'AI智能训练计划生成失败'
    } else {
      msg.value = '未知返回'
    }
  } catch (e) {
    msg.value = '网络或服务器错误'
  } finally {
    aiLoading.value = false
  }
}

// 保存计划
const onSavePlan = async () => {
  if (!plan.value.length) return
  aiLoading.value = true
  try {
    await fetch('http://localhost:8080/api/plan/save', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
        'Authorization': userStore.token
      },
      body: JSON.stringify({
        username: username.value,
        plan: plan.value
      })
    })
    msg.value = '训练计划已保存'
  } catch (e) {
    msg.value = '保存失败'
  } finally {
    aiLoading.value = false
  }
}

// 删除计划
const onDeletePlan = async () => {
  aiLoading.value = true
  try {
    await fetch('http://localhost:8080/api/plan/delete', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
        'Authorization': userStore.token
      },
      body: JSON.stringify({
        username: username.value
      })
    })
    plan.value = []
    msg.value = '计划已删除'
  } catch (e) {
    msg.value = '删除失败'
  } finally {
    aiLoading.value = false
  }
}
</script>