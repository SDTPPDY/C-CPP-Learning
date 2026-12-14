# 力扣刷题截图工具

把力扣（leetcode.cn）上**已通过**的题目，按数据结构章节批量截成图，并打包成
`栈和队列.zip`、`树与二叉树.zip` 这种形式，直接交作业用。

全程自动：浏览器自己翻页、自己点开提交记录、自己滚动、自己截图，不需要你手动截。

截图长这样：深色主题、左边「题目描述 + 已解答 ✓」、右边「通过 + 提交时间 + 完整代码」。

---

## 一、换一台电脑怎么跑起来

### 1. 装环境（只需一次）

需要 **Node.js ≥ 18** 和 **Python 3**（Python 只用来打 zip 包）。

```bash
# 克隆仓库后进入本目录
cd tools/leetcode-capture

# 装依赖（约 2 个包）
npm install

# 下载 Playwright 自带的 Chromium（约 150MB，只需一次）
npx playwright install chromium
```

> macOS / Windows / Linux 都一样。Windows 上把 `python3` 换成 `python`。

### 2. 登录（只需一次）

```bash
npm run fetch
```

会弹出一个 **Chromium 窗口**（注意：这不是你平时的浏览器），停在力扣登录页。
在这个窗口里扫码或输账号密码登录，**登录成功后脚本会自动继续**，把题目数据抓下来，
并把登录凭证存进 `data/cookies.json`。

看到类似输出就成功了：

```
07:28:06 登录态有效：你的用户名
07:28:06 已通过 101/101
07:28:15 写出 data/data.json：通过 101 题 {"EASY":80,"MEDIUM":20,"HARD":1}
```

为什么还要存 cookie：力扣的 `LEETCODE_SESSION` 是**会话 cookie**，浏览器一关就失效，
不存下来的话每次跑都要重新登录。存了之后，只要不点"退出登录"，几个月内都不用再登。

### 3. 归类 + 截图 + 打包

```bash
npm run chapters   # 按算法标签归到各章节，输出分布
npm run shots      # 逐题截图（101 题约 20 分钟）
npm run zip        # 每章打一个 zip
```

或者一条命令跑完：`npm run all`

产物在仓库根目录：

```
数据结构刷题截图/
├── 线性表/
│   ├── 01_两数之和.png
│   ├── 02_训练计划 II.png
│   └── ...
├── 树与二叉树/
├── 栈和队列/
├── 图/
├── 查找/
├── 排序/
├── 串/
├── 线性表.zip          ← 交作业就传这些
├── 树与二叉树.zip
└── manifest.json       ← 每题的行数/是否已解答，方便核对
```

---

## 二、常见操作

### 只截某一章

```bash
node step3_shots.mjs --chapter=图
```

### 先看 3 张效果再决定

```bash
node step3_shots.mjs --limit=3
```

### 某张截糊了想重截

直接删掉那个 png 再跑一次即可——脚本会跳过已存在的文件（断点续跑）。

### 章节归类不对

打开 `step2_chapters.mjs`：

- `WEIGHTS`：标签 → 章节的权重表。比如想让哈希表题都进「查找」，
  调大 `'查找': { 'hash-table': 3 }` 的数字。
- `OVERRIDE`：个别题手动钉死，例如 `'two-sum': '查找'`。

改完重新 `npm run chapters && npm run shots`（已有图片会被跳过，只有新归类的题会补截）。

### 想改图片风格

- **浅色主题**：`step3_shots.mjs` 里删掉 `page.emulateMedia({ colorScheme: 'dark' })` 那一行。
- **清晰度**：`open({ width })` 里的 `deviceScaleFactor`（`lc_core.mjs`）控制，
  默认 `2`（Retina 两倍图）。改成 `1` 图片小一半，改 `3` 更清晰但文件更大。
- **裁掉顶部导航条**：截图 clip 的 `y: 46` 就是这个偏移量，想保留导航栏就改成 `0`。

---

## 三、实现原理（想改代码时看）

1. **拿数据**：不解析网页 HTML，直接调力扣自己的 GraphQL 接口
   （`problemsetQuestionList` 拿已通过题目 + 标签，`submissionList` 拿提交历史）。
   理由：页面结构会变，接口字段相对稳定；而且比 REST 分页接口不容易被限流
   （`/api/submissions/` 翻第二页就返回 403）。
2. **登录态**：Playwright 持久化 profile + `cookies.json` 双保险。
3. **截图**：先打开某题的「提交记录」页 → 点最新一条「通过」→ 右栏变成提交详情
   → 再把左栏切回「题目描述」→ 注入一段 CSS 把代码区的高度限制去掉
   （等价于点开「查看更多」）→ 按代码实际高度调整视口 → 截图。
4. **命名**：章节目录 + 章节内序号 + 页面标题（去掉力扣后缀和题号）。

关键代码都在 `lc_core.mjs` 的 `captureProblem()` 里，改截图逻辑只需要动这一个函数。

---

## 四、已知限制 / 踩坑记录

| 现象 | 原因 | 处理 |
|---|---|---|
| 跑完提示要登录 | `cookies.json` 过期，或你在别处点了"退出登录" | 重新 `npm run fetch` 登一次 |
| `401 身份认证信息未提供` | 登录没真正完成（扫了码没确认） | 重新登录，确认右上角出现头像 |
| `403 您没有执行该操作的权限` | 用了 REST 分页接口且请求太快 | 本项目已改用 GraphQL，无需处理 |
| 代码被截断、只有 8 行 | 「查看更多」没展开 | 已用 CSS 解除高度限制；若失效，检查 `EXPAND_CODE` 的选择器 |
| 截图底部大片空白/被切 | 视口高度没贴合代码 | `captureProblem()` 内有 4 轮自适应，一般不会出现 |
| Windows 解压后文件名乱码 | 系统 `zip` 命令不写 UTF-8 标记 | 用 `step4_zip.py` 打包（本项目默认就是） |

---

## 五、别提交这两个东西

`data/profile/`（浏览器配置，几百 MB）和 `data/cookies.json`（等于你的登录凭证）
已经在仓库根 `.gitignore` 里排除，**不要**强行 `git add -f`，否则账号就泄了。
