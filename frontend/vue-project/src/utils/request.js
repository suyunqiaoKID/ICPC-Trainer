export async function request(url, options = {}) {
  const headers = { ...(options.headers || {}) }
  const token = localStorage.getItem('token')
  if (token) {
    headers['Authorization'] = token // 或 'Bearer ' + token，按后端要求
  }
  return fetch(url, { ...options, headers })
}

export async function register(username, password) {
  const res = await request('http://localhost:8080/api/user', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ username, password })
  })
  return res.json()
}