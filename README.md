# ICPCTrainer —— 智能算法训练平台

## 项目简介

ICPCTrainer 是一个面向算法竞赛爱好者的智能训练平台，融合了 Codeforces 题库、AI智能推荐、个性化训练计划、做题进度管理与动态 Rating 体系。平台支持 C++ 后端、Vue3 前端与 Python AI服务，致力于为用户提供科学、高效、个性化的算法成长路径。

---

## 主要功能

- **AI智能训练计划**  
  基于用户历史、能力、目标，智能生成每日训练题单，题目难度分布合理，支持个性化目标设定。

- **Codeforces题库集成**  
  自动拉取上万道 Codeforces 题目，支持按标签、难度筛选，题目均带有直达 Codeforces 链接。

- **做题进度管理**  
  用户可实时上报做题进度，系统自动判定题目完成状态，训练计划界面直观展示已完成/未完成。

- **训练计划保存与管理**  
  用户可选择保存/删除训练计划，计划持久化于本地 json 文件，随时回顾与复用。

- **动态 Rating 体系**  
  结合计划难度与完成度，智能加减分，激励用户进步，防止高分用户“摆烂”，新用户快速成长。

- **安全认证与 CORS 支持**  
  全流程 token 校验，支持跨域前后端分离部署。

---

## 技术架构

- **后端：C++17**
  - RESTful API（cpp-httplib）
  - 用户/题库/计划管理（UserManager/ProblemManager/AIPlanHelper）
  - 持久化存储（users.json、plans/）
  - 与 Python AI服务对接

- **AI服务：Python FastAPI**
  - DeepSeek API 接入
  - 智能训练计划生成

- **前端：Vue3 + Element Plus**
  - 训练计划生成与展示
  - 计划保存/删除/进度管理
  - 用户认证与信息展示

---

## 快速开始

1. **后端编译与运行**
```sh

mkdir build && cd build
cmake ..
make
./ICPCTrainer

```
默认监听端口：8080

2. **前端启动**
```sh

cd frontend/vue-project
npm install
npm run dev

```
默认端口：5173

3. **AI服务启动**
```sh
cd ai_service
python main.py
```
默认端口：8000

## 亮点与特色

- AI赋能：训练计划不再“随机”，而是结合大模型理解用户成长路径，动态调整推荐。
- Rating体系：完成高难度计划可大幅加分，低完成度高分用户会被扣分，激励进步。
- 题目直链：每道题目均带有 Codeforces 直达链接，刷题体验流畅。
- 进度可视化：计划界面一目了然，已完成/未完成状态清晰标注。
- 计划管理：支持计划保存、删除，历史计划随时回顾。


## 贡献与交流
- 欢迎算法爱好者、开发者参与项目建设！
- 如有建议、Bug反馈或功能需求，请提交 Issue 或 PR。

## 致谢
感谢 Codeforces、DeepSeek、开源社区的支持。
愿 ICPCTrainer 助你算法之路更高效、更智能、更有趣！
