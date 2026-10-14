# cpp-intro-site

用 **C++ 写的静态站点生成器**做出来的自我介绍主页。生成器读 `content/` 里的配置和 Markdown，产出纯静态的 HTML / CSS / JS，推到 GitHub Pages 就能访问。

这个项目里 **没有任何 `.html` / `.css` / `.js` 源文件**：页面骨架、样式表、动效脚本全部写在 `src/*.cpp` 里（raw string literal），由生成器写进输出目录。想看页面长什么样，就打开对应的 `.cpp`。

**成品放在哪**：这个仓库的成品就放在**仓库根目录**——GitHub Pages 用分支模式直接发布根目录，所以改完内容跑一次 `./ssg content .` 就是线上看到的样子。走 GitHub Actions 的话，产物写进 `dist/` 并只上传 `dist/`（源码不会混进发布目录）。两种模式互不干扰，见下面「上线」。

为什么是"生成器"而不是"C++ 跑在浏览器里"：GitHub Pages 只托管静态文件，不执行服务端程序。所以 C++ 在**构建期**工作——解析 Markdown、渲染模板、生成搜索索引、连头像 SVG 和像素吉祥物的点阵都是它算的，产物是零依赖的 HTML/CSS/JS，能被搜索引擎完整收录。

## 目录

```
仓库根/                 ← 这里就是线上发布出来的东西（全是生成物，别手改）
  index.html             页面骨架      ← src/web_page.cpp   生成
  style.css              样式表        ← src/web_style.cpp  生成
  site.js                行为          ← src/web_script.cpp 生成
  fx.js                  特效          ← src/web_fx.cpp     生成
  avatar.svg             没有头像图时用姓名首字画的
  avatar.webp            头像          ← 从 content/ 复制过来
  wallpaper.jpg          首屏壁纸      ← 从 content/ 复制过来
  favicon.svg  .nojekyll
  README.md  CMakeLists.txt  .gitignore  .gitattributes

src/                  ← C++ 源码（根目录那些成品都是它们生成的）
  main.cpp            流程编排：读配置 → 解析内容 → 生成导航/索引/门/芯片栏 → 输出
  markdown.cpp        极简 Markdown 解析
  template.cpp        {{key}} 占位符替换
  web_page.cpp        →  index.html   页面骨架
  web_style.cpp       →  style.css    样式表（分三段：骨架 / 内容 / 门与特效）
  web_script.cpp      →  site.js      行为：主题、侧栏、导航、查找、进场编排、门、视差
  web_fx.cpp          →  fx.js        特效：像素火焰、光标粒子、芯片电流、像素 WELCOME
  assets.hpp          上面四个 cpp 的接口

content/              ← 你只改这里
  config.txt          站点配置（姓名、主题色、门的按钮文案…）
  about.md            关于我（连续以「名字：」开头的行会变成对话气泡；
                      末尾写 `- 名称 | 百分比` 会在最下面生成一条自评进度条）
  skills.md           技能：## 分组（一个大框）/ - 名称 | 百分比（框里的小框）
  projects.md         项目：每个 ## 一张卡片
  timeline.md         经历：- 时间 | 标题 | 描述
  avatar.jpg          头像（不放就用姓名首字生成的 SVG）
  wallpaper.jpg       首屏壁纸（不放就是纯色背景）

.github/workflows/deploy.yml   Actions 模式的工作流（放在别的地方不生效）

dist/                 ← 本地/Actions 构建时的输出目录，已 gitignore
```

## 本地跑

有 CMake：

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/ssg content dist
```

没有 CMake，直接编译也行：

```bash
g++ -std=c++17 -O2 -Isrc src/main.cpp src/markdown.cpp src/template.cpp \
    src/web_page.cpp src/web_style.cpp src/web_script.cpp src/web_fx.cpp -o ssg
./ssg content dist
```

生成到哪，由第二个参数决定：

| 命令 | 产物写到哪 | 什么时候用 |
|---|---|---|
| `./ssg content .` | 直接写进仓库根目录 | 分支模式发布：改完内容跑一次，提交推送就上线 |
| `./ssg content docs` | 写进 `docs/`（目录会自己建） | 想让成品待在子目录里时 |
| `./ssg content dist` | 写进 `dist/` | 本地预览；GitHub Actions 也是用它（`dist/` 已 gitignore） |

预览：

```bash
./ssg content dist --no-gate      # 本地预览时跳过进场门，省得每次都点一下
cd dist && python -m http.server 8000    # 打开 http://localhost:8000
```

`--no-gate` 只影响这一次生成，不改 `config.txt`，也不影响线上。

## 上线 GitHub Pages

**这个仓库用的是分支模式**（成品就提交在仓库根目录）：

- **Settings → Pages → Build and deployment → Source** 选 **Deploy from a branch**
- 分支 `main`、目录 **`/(root)`**，保存后访问 `https://moli50249.github.io/Moli-s-dream/`

根目录里已经有 `index.html`，所以保存完就能打开，不用等构建。以后改内容的流程：

```bash
# 1. 改 content/ 里的文件
# 2. 重新生成成品（直接写进仓库根目录）；没编译过就先编译生成器：
#    g++ -std=c++17 -O2 -Isrc src/*.cpp -o ssg
./ssg content .
# 3. 提交推送，一分钟左右线上就更新
git add -A && git commit -m "更新内容" && git push
```

**想让 GitHub 每次自动构建（Actions 模式）**：把第 2 步交给 CI ——
**Source** 改成 **GitHub Actions**，之后每次 push 到 `main`，`.github/workflows/deploy.yml`
就会用 `g++` 编译生成器 → 把成品生成到 `dist/` → 只发布 `dist/`。
注意工作流**必须放在 `.github/workflows/` 里**，丢在仓库根目录是不生效的。

两种模式不打架：分支模式发布仓库根里提交好的成品，Actions 模式发布 `dist/` 里现构建的成品。选一种就行。

- 仓库名为 `你的用户名.github.io` → 地址是 `https://你的用户名.github.io`
- 其他仓库名 → 地址是 `https://你的用户名.github.io/仓库名`

**自定义域名**：`config.txt` 里填 `domain = example.com`（生成器会自动产出 `CNAME` 文件），再到域名服务商加一条 CNAME 记录指向 `你的用户名.github.io`。

## 页面结构

```
┌──────────┬────────────────────────────────┐
│ 左侧导航  │  首屏：壁纸 + 头像 + 名字/简介   │
│ （竖排）  │────────────────────────────────│
│ 01 关于我 │  正文区块（磨砂玻璃面板）        │
│ 02 技能   │  关于我 / 技能 / 项目 / 经历     │
│ 03 项目   │────────────────────────────────│
│ 04 经历   │  05 核心面板：芯片 + 四周电流    │
│ 05 核心面板│───────────────────────────────│
│ 快速查找… │  页脚                          │
└──────────┴────────────────────────────────┘
   ↑ 上面是壁纸，往下过渡到深色背景；深色背景里有像素火焰与光标粒子
```

## 页面特性

**进场门（仿"封面页"的那种）**
- 四屏轮播：封面（壁纸 + 欢迎牌 + 像素吉祥物横条）→ 头像与自述 → 站内速览 → 联系方式
- 圆点切换、鼠标滚轮翻页、键盘 ←/→、手机上左右滑动；每 7 秒自动翻一页，鼠标移上去就暂停
- 大按钮确认；按钮上的文案、配色都能在 `config.txt` 里改（`gate_btn` / `gate_accent`）
- 门只是覆盖在正文之上的一层，正文始终完整存在于 HTML 里 —— 搜索引擎和微信/QQ 的链接预览照常抓得到内容；JS 不可用时门不显示，不存在"点不进去"

**进门后的 WELCOME 像素动画**
- 文字在低分辨率画布上绘制再整数倍放大，是**真正的方块像素**，不依赖像素字体，换机器表现一致
- 配 RGB 通道错位的故障位移、扫描线、逐字点亮的节奏，下方是启动日志和分段进度条
- `age_gate = off` 时它照样播（一进来就能看到），只有 `welcome = off` 才彻底关掉

**左侧竖排导航**
- 当前区块自动高亮，高亮滑块用逐帧补间滑过去，不是硬切
- 侧栏右缘有一条竖向进度条；窄屏时侧栏收成抽屉，顶部换成一条横向进度线
- **快速查找**：输入即可搜全部内容（区块名、自述、技能、项目、经历、规格），↑/↓ 选择、回车跳转并高亮命中处，按 `/` 直接聚焦搜索框
- 搜索索引是 C++ 在生成时算好、以内嵌 JSON 交给前端的（不是前端扫描 DOM）

**特效（全部手写）**
- **像素火焰**：几个大方块从画面底部往上升，越升越暗（底部接近白青，顶部化进深蓝背景）、越透明；另有更小更快的亮点往上窜当火星。格子很大（整屏只有几十列），所以是"几块大像素"而不是细碎火苗
- **光标粒子**：跟随鼠标的像素碎屑，带惯性和重力，点击时炸开一圈
- **芯片栏**（05 核心面板）：中间一颗方芯片（四边脚位 + 内部裸片网格），四条边各引出曼哈顿走线，脉冲顺着走线往芯片里涌，到达脚位就闪一下
- **技能区**：`## 分组` 渲染成一个大框（标题 + 条目数），每个技能是大框里独立的小框，进度条长在小框里；进视口时逐个小框错峰弹出、条子带一点弹簧过冲（但不会冲过 100%）
- 首屏视差、打字机、卡片光晕跟随鼠标、技能条弹簧计数、滚动进场错峰

**动效开关（`motion` / `welcome`）**

动效**由页面配置决定，不看系统设置**：

| 配置 | 含义 |
|---|---|
| `motion = always`（默认） | 全部动效由页面自己说了算，系统开了「减少动态效果」也照播 |
| `motion = auto` | 跟随系统的 `prefers-reduced-motion` |
| `welcome = always` | 进门后的像素动画无论如何都播 |
| `welcome = auto` | 跟随系统设置 |
| `welcome = off` | 完全不生成 WELCOME 层 |

`motion = always` 时页面里的滚动进场、滑块、进度、打字机、粒子都不依赖 CSS transition 的时长，而是 `requestAnimationFrame` 逐帧算的 —— 所以换台电脑、换个系统设置，节奏都一样。

**其它**
- 深色 / 浅色双主题，首次访问跟随系统，手动切换后记住选择；画布特效的颜色也从 CSS 变量里取，会跟着主题换
- 区块内容为空时整段自动隐藏
- 响应式；`print` 样式可以直接打印成简历（打印时隐藏侧栏、特效、门）

## 换成你自己的

只改 `content/` 下的文件就够了。想改动版式就改 `src/web_style.cpp`，改完重新跑一次生成器。

主题色在 `config.txt` 里：`accent` / `accent2` / `accent3`（支持 `#rgb` 或 `#rrggbb`），C++ 会把它注入 CSS 变量，并顺手做两件事：

- **按钮文字黑白自适应**：主题色偏浅时白字会看不清，C++ 算完亮度自动换成深字。
- **浅色模式自动压暗**：浅色强调色在白底上等于看不见，浅色主题下会用压暗后的变体。

所以放心选浅色当主题色，可读性由生成器兜着。

新增的配置项：

| 键 | 作用 |
|---|---|
| `gate_accent` | 门上那个确认按钮的底色（默认 `#ff7a18`，图 1 那种橙） |
| `chip_label` / `chip_sub` | 芯片栏里芯片上的丝印文字与副标题 |
| `gate_btn` / `gate_note` | 按钮文案 / 按钮下面那行小字 |
| `gate_links` | 门上九宫格的入口，格式 `标签:目标, 标签:目标`，`@github` / `@email` 会自动替换 |

门上横条左边那只像素小人是**在 C++ 里用字符网格画的**（`src/main.cpp` 里的 `kMascot`，23×19 格）：`#` 黑线、`C`/`c` 深青与浅青、`w` 图案内部的白，其余通用色给别的图留着（`s` 皮肤、`h` 头发、`p` 眼睛、`k` 深色…）。生成时 C++ 会**从四边往里漫水**，把黑线外面的空白判成背景（透明），只留被黑线围住的白——所以它在深色横条上是一个干净的白色骷髅轮廓，而不是一张白方块。待机时会上下跳一格，青蓝色块轻轻呼吸。想换一只，改几行字符就行。

## 已知边界

- Markdown 支持 `#` 标题（`# 标题` 和 `#标题` 都行）、`-` 列表、`---` 分隔线、段落，以及 `**粗体**`、`*斜体*`、`` `代码` ``、`[链接]()` 四种行内标记。够写个人主页，不够写博客——需要更多就扩 `src/markdown.cpp`。
- `about.md` 里的对话格式：连续以「名字：」开头的行会渲染成一组聊天气泡，中间的空行不会打断分组；全角「：」和半角「:」都认。搜索时这些句子的关键词会带上说话人（搜"莫璃"能全找出来）。
- `about.md` **没有注释语法**——里面的每一行都会渲染到页面上（`#` 开头是标题，比如开头的 `#个人简介`）。末尾的 `- 名称 | 百分比`（带竖线和数字）会被 C++ 收成"自评条"放在区块最下面，可以写多条；不带竖线的 `- xxx` 还是普通列表项。
- 头像默认用姓名首字生成的 SVG。想放真照片，把图片命名为 `avatar.png`（或 `.jpg` / `.jpeg` / `.webp`）丢进 `content/`，生成器会自动复制并切换引用——不用改模板，重新生成也不会丢。
- 门和 WELCOME 层会给整页加 `overflow` 控制；**仓库根目录里的那些成品和 `dist/` 都是生成物，别手改**——改 `content/` 或 `src/` 再重新生成，否则下次生成就被覆盖。
- 构建配置（`CMakeLists.txt`、`.github/workflows/deploy.yml`）不是 C++：前者是编译器的输入，后者是 GitHub Actions 的格式要求。站点本身的源码 100% 在 `src/*.cpp`。
