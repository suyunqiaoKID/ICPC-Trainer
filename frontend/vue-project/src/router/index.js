import { createRouter, createWebHistory } from 'vue-router'
import Home from '../views/Home.vue'
import Login from '../views/Login.vue'
import Register from '../views/Register.vue'
import Problems from '../views/Problems.vue'
import Plan from '../views/Plan.vue'
import Profile from '../views/Profile.vue'
import History from '../views/History.vue'

const routes = [
  { path: '/', name: 'Home', component: Home },
  { path: '/login', name: 'Login', component: Login },
  { path: '/register', name: 'Register', component: Register },
  { path: '/problems', name: 'Problems', component: Problems },
  { path: '/plan', name: 'Plan', component: Plan },
  { path: '/profile', name: 'Profile', component: Profile },
  { path: '/history', name: 'History', component: History }
]

const router = createRouter({
  history: createWebHistory(),
  routes
})

export default router