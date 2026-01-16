<!-- filepath: src/components/AIPlanResult.vue -->
<template>
  <div v-if="plan">
    <h3>AI智能训练计划</h3>
    <div v-for="day in plan.plan" :key="day.day" class="ai-plan-day">
      <strong>第{{ day.day }}天：</strong>
      <ul>
        <li v-for="p in day.problems" :key="p.id">
          {{ p.id }} - {{ p.name }}（难度：{{ p.rating }}，标签：{{ p.tags.join(', ') }})
        </li>
      </ul>
    </div>
    <div class="ai-plan-summary" v-if="plan.summary">
      <strong>本周建议：</strong>{{ plan.summary }}
    </div>
  </div>
  <div v-else>
    <em>暂无AI训练计划</em>
  </div>
</template>

<script setup>
defineProps({
  plan: Object
})
</script>

<style scoped>
.ai-plan-day {
  margin-bottom: 12px;
}
.ai-plan-summary {
  margin-top: 16px;
  color: #409EFF;
}
</style>