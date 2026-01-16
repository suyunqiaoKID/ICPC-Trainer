<!-- filepath: src/views/Home.vue -->
<template>
  <el-card class="home-card" shadow="hover">
    <div class="home-banner">
      <img src="https://img.icons8.com/color/96/000000/algorithm.png" class="home-logo" />
      <div>
        <h2>欢迎来到 <span class="brand">ICPC Trainer</span></h2>
        <p class="desc">一个专为算法训练和竞赛准备打造的在线平台，支持题库、训练计划、历史上报等多种功能。</p>
      </div>
    </div>
    <el-divider />
    <div class="home-actions">
      <el-button type="primary" size="large" @click="$router.push('/problems')">开始刷题</el-button>
      <el-button size="large" @click="$router.push('/plan')">生成训练计划</el-button>
    </div>
  </el-card>
</template>

<style scoped>
.home-card {
  max-width: 600px;
  margin: 48px auto 0 auto;
  padding: 32px 32px 24px 32px;
  background: linear-gradient(135deg, #f8fbff 60%, #e3f0ff 100%);
}
.home-banner {
  display: flex;
  align-items: center;
  gap: 32px;
}
.home-logo {
  width: 80px;
  height: 80px;
  border-radius: 18px;
  box-shadow: 0 2px 12px #b3d8ff44;
  background: #fff;
}
.brand {
  color: #409EFF;
  font-weight: bold;
  letter-spacing: 1px;
}
.desc {
  color: #666;
  margin-top: 8px;
  font-size: 16px;
}
.home-actions {
  display: flex;
  justify-content: center;
  gap: 24px;
  margin-top: 24px;
}
</style>