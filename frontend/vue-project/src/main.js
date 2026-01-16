import { createApp } from 'vue'
import App from './App.vue'
import router from './router'
import { createPinia } from 'pinia'
import ElementPlus from 'element-plus'
import 'element-plus/dist/index.css'
import './assets/global.css'

const app = createApp(App)
const pinia = createPinia()
app.use(pinia)
app.use(router)
app.use(ElementPlus)

// 路由守卫：放在 pinia 初始化后
import { useUserStore } from '@/store/userStore'
router.beforeEach((to, from, next) => {
  const userStore = useUserStore()
  const publicPages = ['Home', 'Login', 'Register', 'Problems']
  if (!userStore.isLoggedIn && !publicPages.includes(to.name)) {
    next({ name: 'Login' })
  } else {
    next()
  }
})

app.mount('#app')