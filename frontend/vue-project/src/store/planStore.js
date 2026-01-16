import { defineStore } from 'pinia'
import { generateAIPlan } from '@/api/plan'

export const usePlanStore = defineStore('plan', {
  state: () => ({
    aiPlan: null,
    loading: false,
    errorMsg: ''
  }),
  actions: {
    async fetchAIPlan(params) {
      this.loading = true
      this.errorMsg = ''
      try {
        const res = await generateAIPlan(params)
        if (res.status === 'ok') {
          this.aiPlan = res.plan
        } else {
          this.errorMsg = res.message || 'AI生成失败'
        }
      } catch (e) {
        this.errorMsg = '网络或服务器错误'
      } finally {
        this.loading = false
      }
    },
    clearAIPlan() {
      this.aiPlan = null
      this.errorMsg = ''
    }
  }
})