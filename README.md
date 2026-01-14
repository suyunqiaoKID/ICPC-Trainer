# ICPCTrainer

ICPCTrainer 是一个基于 C++ 后端与 Vue3 + Element Plus 前端的训练平台，支持用户注册、登录、题库浏览、训练计划生成、训练历史上报、Codeforces 校验等功能。

## 技术栈

- **后端**：C++17、cpp-httplib、nlohmann_json、OpenSSL
- **前端**：Vue3、Element Plus、Pinia、Vue Router
- **构建工具**：CMake、Vite

## 功能简介

- 用户注册、登录、Token认证
- 题库浏览与筛选，支持 Codeforces 题目
- 训练计划自动生成
- 训练历史上报与查询
- Codeforces 题目通过校验
- 前后端分离，支持 CORS 跨域
- 登录态管理，支持自动跳转与退出登录

## 目录结构

```
workspace/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── UserManager.h/cpp
│   ├── ProblemManager.h/cpp
│   ├── TrainingPlanManager.h/cpp
│   └── CodeforcesHelper.h/cpp
├── include/
├── frontend/
│   └── vue-project/
│       ├── src/
│       │   ├── views/
│       │   ├── store/
│       │   ├── utils/
│       │   ├── assets/
│       │   └── App.vue
│       ├── public/
│       ├── package.json
│       └── vite.config.js
└── build/
```

## 快速开始

### 后端

1. **依赖安装**
   - 需要 C++17 编译器、CMake、OpenSSL、nlohmann_json
   - Ubuntu: `sudo apt install build-essential cmake libssl-dev`
   - Windows: 安装 Visual Studio、OpenSSL

2. **编译**
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

3. **运行**
   ```bash
   ./ICPCTrainer
   ```
   默认监听 `0.0.0.0:8080`

### 前端

1. **依赖安装**
   ```bash
   cd frontend/vue-project
   npm install
   ```

2. **开发启动**
   ```bash
   npm run dev
   ```
   默认访问 [http://localhost:5173](http://localhost:5173)

## 常见问题

- **CORS 错误**：请确保后端所有接口和 OPTIONS 预检都返回正确的 CORS 响应头。
- **https 访问失败**：请确保已正确链接 OpenSSL 并定义 `CPPHTTPLIB_OPENSSL_SUPPORT`。
- **Token 无效**：请确保前端请求自动带上 Authorization 头，且后端校验逻辑一致。

## 贡献

欢迎 issue、PR 和建议！

## License

MIT