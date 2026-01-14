<!-- filepath: frontend/vue-project/src/App.vue -->
<template>
  <el-container style="min-height: 100vh;">
    <el-header>
      <el-menu mode="horizontal" :default-active="activeMenu" router>
        <el-menu-item index="Home" @click="goHome">ICPC训练平台</el-menu-item>
        <el-menu-item index="Problems" v-if="userStore.isLoggedIn" @click="goProblems">题库</el-menu-item>
        <el-menu-item index="Plans" v-if="userStore.isLoggedIn" @click="goPlans">训练计划</el-menu-item>
        <el-menu-item index="History" v-if="userStore.isLoggedIn" @click="goHistory">训练历史</el-menu-item>
        <el-menu-item index="Profile" v-if="userStore.isLoggedIn" @click="goProfile">个人中心</el-menu-item>
        <div style="flex:1"></div>
        <template v-if="userStore.isLoggedIn">
          <el-dropdown>
            <span class="el-dropdown-link">
              {{ userStore.username }} <el-icon><el-icon-user /></el-icon>
            </span>
            <template #dropdown>
              <el-dropdown-menu>
                <el-dropdown-item @click="onLogout">退出登录</el-dropdown-item>
              </el-dropdown-menu>
            </template>
          </el-dropdown>
        </template>
        <template v-else>
          <el-menu-item index="Login" @click="goLogin">登录</el-menu-item>
          <el-menu-item index="Register" @click="goRegister">注册</el-menu-item>
        </template>
      </el-menu>
    </el-header>
    <el-main>
      <router-view />
    </el-main>
  </el-container>
</template>

<script setup>
import { useRouter, useRoute } from 'vue-router'
import { useUserStore } from '@/store/userStore'
import { ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import { User as ElIconUser } from '@element-plus/icons-vue'

const router = useRouter()
const route = useRoute()
const userStore = useUserStore()
const activeMenu = ref(route.name || 'Home')

watch(
  () => route.name,
  (name) => {
    activeMenu.value = name
  }
)

function goHome() {
  router.push({ name: 'Home' })
}
function goProblems() {
  router.push({ name: 'Problems' })
}
function goPlans() {
  router.push({ name: 'Plan' })
}
function goHistory() {
  router.push({ name: 'History' })
}
function goProfile() {
  router.push({ name: 'Profile' })
}
function goLogin() {
  router.push({ name: 'Login' })
}
function goRegister() {
  router.push({ name: 'Register' })
}
function onLogout() {
  userStore.logout()
  ElMessage.success('已退出登录')
  router.push({ name: 'Login' })
}
</script>

<style scoped>
.el-header {
  background: #fff;
  box-shadow: 0 2px 8px #f0f1f2;
  padding: 0;
}
.el-menu {
  border-bottom: none;
  width: 100%;
  align-items: center;
}
.el-dropdown-link {
  cursor: pointer;
  display: flex;
  align-items: center;
  gap: 4px;
  font-weight: bold;
}
</style>