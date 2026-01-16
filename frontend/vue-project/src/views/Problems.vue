<!-- filepath: src/views/Problems.vue -->
<template>
  <el-card class="problems-card" shadow="hover">
    <h2>题库列表</h2>
    <div class="problems-filter">
      <el-input
        v-model="search"
        placeholder="搜索题目名"
        clearable
        size="large"
        style="width: 200px;"
        @input="handleFilter"
      />
      <el-input-number
        v-model="minRating"
        :min="0"
        :max="maxRating"
        label="最小难度"
        placeholder="最小难度"
        size="large"
        style="width: 120px;"
        @change="handleFilter"
      />
      <el-input-number
        v-model="maxRating"
        :min="minRating"
        :max="10000"
        label="最大难度"
        placeholder="最大难度"
        size="large"
        style="width: 120px;"
        @change="handleFilter"
      />
      <el-select
        v-model="selectedTag"
        placeholder="筛选标签"
        clearable
        size="large"
        style="width: 150px;"
        @change="handleFilter"
      >
        <el-option
          v-for="tag in allTags"
          :key="tag"
          :label="tag"
          :value="tag"
        />
      </el-select>
      <el-button
        @click="fetchProblems"
        type="primary"
        size="large"
        :loading="loading"
        :disabled="loading"
      >
        刷新题库
      </el-button>
    </div>
    <el-alert v-if="error" :title="error" type="error" show-icon style="margin-bottom: 1rem;" />
    <div v-if="loading" class="problems-loading">
      <el-icon><i class="el-icon-loading"></i></el-icon> 加载中...
    </div>
    <el-table
      v-if="pagedProblems.length && !loading"
      :data="pagedProblems"
      style="width: 100%;"
      height="400"
      :default-sort = "{prop: 'rating', order: 'ascending'}"
      border
      class="problems-table"
    >
      <el-table-column prop="cfId" label="编号" width="120">
        <template #default="scope">
          <span class="cf-id">{{ scope.row.contestId }}{{ scope.row.index }}</span>
        </template>
      </el-table-column>
      <el-table-column prop="name" label="题目">
        <template #default="scope">
          <a
            :href="getCfUrl(scope.row)"
            target="_blank"
            class="cf-link"
          >
            {{ scope.row.name }}
          </a>
        </template>
      </el-table-column>
      <el-table-column prop="rating" label="难度" width="80" />
      <el-table-column prop="tags" label="标签">
        <template #default="scope">
          <el-tag
            v-for="tag in scope.row.tags"
            :key="tag"
            size="small"
            class="tag"
          >{{ tag }}</el-tag>
        </template>
      </el-table-column>
    </el-table>
    <div v-if="!pagedProblems.length && !loading && !error" class="problems-empty">
      暂无题目
    </div>
    <div class="problems-pagination" v-if="!loading && filteredProblems.length">
      <el-pagination
        background
        layout="prev, pager, next, jumper"
        :total="filteredProblems.length"
        :page-size="pageSize"
        :current-page="currentPage"
        @current-change="handlePageChange"
      />
    </div>
  </el-card>
</template>

<script setup>
import { ref, computed } from 'vue'
const problems = ref([])
const error = ref('')
const loading = ref(false)

const search = ref('')
const minRating = ref(0)
const maxRating = ref(10000)
const selectedTag = ref('')

const currentPage = ref(1)
const pageSize = 20

// 获取所有标签
const allTags = ref([])
const updateAllTags = () => {
  const tagSet = new Set()
  problems.value.forEach(p => {
    if (Array.isArray(p.tags)) {
      p.tags.forEach(tag => tagSet.add(tag))
    }
  })
  allTags.value = Array.from(tagSet).sort()
}

const fetchProblems = async () => {
  error.value = ''
  loading.value = true
  try {
    const res = await fetch('http://localhost:8080/api/problems')
    const data = await res.json()
    problems.value = data
    updateAllTags()
    handleFilter()
  } catch (e) {
    error.value = '获取题库失败'
  }
  loading.value = false
}

// 过滤和搜索
const filteredProblems = ref([])
const handleFilter = () => {
  let arr = problems.value
  if (search.value) {
    arr = arr.filter(p => p.name && p.name.toLowerCase().includes(search.value.toLowerCase()))
  }
  arr = arr.filter(p => p.rating >= minRating.value && p.rating <= maxRating.value)
  if (selectedTag.value) {
    arr = arr.filter(p => Array.isArray(p.tags) && p.tags.includes(selectedTag.value))
  }
  filteredProblems.value = arr
  currentPage.value = 1
}

// 分页
const pagedProblems = computed(() => {
  const start = (currentPage.value - 1) * pageSize
  return filteredProblems.value.slice(start, start + pageSize)
})

const handlePageChange = (page) => {
  currentPage.value = page
}

// 生成 Codeforces 题目链接
const getCfUrl = (row) => {
  return `https://codeforces.com/contest/${row.contestId}/problem/${row.index}`
}

fetchProblems()
</script>

<style scoped>
.problems-card {
  max-width: 1100px;
  margin: 32px auto 0 auto;
  padding: 32px 32px 24px 32px;
}
.problems-filter {
  margin-bottom: 1rem;
  display: flex;
  flex-wrap: wrap;
  gap: 1rem;
  align-items: center;
}
.problems-loading {
  text-align: center;
  margin: 1rem;
  color: #409EFF;
  font-size: 18px;
}
.problems-empty {
  text-align: center;
  margin: 1rem;
  color: #888;
}
.problems-pagination {
  margin-top: 1rem;
  text-align: center;
}
.cf-link {
  color: #409EFF;
  text-decoration: underline;
  font-weight: 500;
}
.cf-link:hover {
  color: #1d78c1;
}
.tag {
  margin-right: 4px;
  border-radius: 6px !important;
}
.cf-id {
  font-family: 'Consolas', monospace;
  color: #666;
}
</style>