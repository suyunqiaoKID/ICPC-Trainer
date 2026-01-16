import { request } from '@/utils/request'

// 生成AI智能训练计划
export async function generateAIPlan({ username, target, daily_time, problems }) {
  const token = localStorage.getItem('token')
  const res = await request('/api/plan/generate', {
    method: 'POST',
    headers: {
      'Content-Type': 'application/json',
      'Authorization': token
    },
    body: JSON.stringify({
      username,
      target,
      daily_time,
      problems
    })
  })
  return res.json()
}