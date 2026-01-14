import { reactive } from 'vue'

const user = reactive({
  name: localStorage.getItem('userName') || '',
  token: localStorage.getItem('userToken') || ''
})

export function setUser(name, token) {
  user.name = name
  user.token = token
  localStorage.setItem('userName', name)
  localStorage.setItem('userToken', token)
}

export function clearUser() {
  user.name = ''
  user.token = ''
  localStorage.removeItem('userName')
  localStorage.removeItem('userToken')
}

export default user