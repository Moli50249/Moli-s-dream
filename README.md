# Moli’s Dream · 莫璃的个人主页

[访问主页](https://moli50249.github.io/Moli-s-dream/)

用 C++17 编写的静态站点生成器。构建时读取 `content/` 里的配置、Markdown 和图片，输出可以直接放在 GitHub Pages 上的 HTML、CSS 和 JavaScript。浏览器运行时无需后端或第三方框架。

- 首页沿用暮色港湾壁纸。点击「全部项目」进入作品索引，按类别筛选，或输入技术名称查找项目。点击卡片或列表项查看详情和源码链接。
- 电脑左侧固定显示目录，随滚动高亮当前章节。宽度不超过 960 像素时，点顶部菜单打开侧边抽屉。按 `/` 打开站内搜索，用方向键选择，按回车跳转。
- 点侧边栏的「像素工作台」或首屏时钟旁的小猫打开工作台。文件夹与正文共用同一份内容，底部的核心面板展示站点信息和芯片动效。
- 「关于我」只统计实际的项目、技术技能和经历。游戏与运动收在「代码之外」，不计入技能数。

## 2027 元旦限定

北京时间 2027 年 1 月 1 日进入首页时，点礼盒或按回车即可拆礼物、看烟花。也可以点「跳过」或按 `Esc`。进入主页后，右下角的「放烟花」可以重复使用。直达作品或章节的链接会跳过礼盒。

活动按访问设备的时钟和北京时间判断。1 月 2 日零点起自动移除开场和按钮，后台标签页恢复显示时也会检查。活动时段外不会请求 `new-year-2027.js`。无需再次部署，来年不会自动重启。

## 彩蛋 · 港湾夜战

在像素工作台点「港湾夜战」载入游戏，选「开始夜航」。每轮先下指令，再操纵小船躲开橙色弹幕和红色光束。选择「开火」时，等游标进入金色区域再发射。也可以选「调频」，在躲避时接住青色菱形，收集三枚信标就能和平通关。受损后有两次修复机会。

- 键盘用方向键或 `WASD` 选指令、移动小船。按空格或 `Z` 确认、发射或开盾。每轮能开一次护盾，持续 1.4 秒。
- 鼠标和触屏都可以点按钮下指令，按住海域拖动小船。
- 按 `P` 暂停或继续。战斗中按 `Esc` 或点击窗口外先暂停，再按 `Esc` 返回工作台。

## 构建与预览

在仓库根目录执行。使用支持 C++17 的编译器，以下两种构建方法任选一种。

**CMake**

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/ssg content dist
```

Windows 使用 Visual Studio 生成器时，最后一行改为 `./build/Release/ssg.exe content dist`。

**g++**

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/*.cpp -o ssg
./ssg content dist
```

PowerShell 下若编译器不展开 `*.cpp`，可显式传入文件列表。

```powershell
$sources = (Get-ChildItem -Path src -Filter *.cpp -File).FullName
g++ -std=c++17 -O2 -Wall -Wextra -Isrc $sources -o ssg.exe
./ssg.exe content dist
```

直接打开 `dist/index.html`，或用 Python 3 启动本地预览，再访问 [http://127.0.0.1:8000/](http://127.0.0.1:8000/)。

```sh
python -m http.server 8000 --bind 127.0.0.1 --directory dist
```

生成器接受 `ssg [内容目录] [输出目录] [--no-gate]`，默认目录为 `content` 和 `dist`。附加 `--no-gate` 只跳过本次生成的进场门。修改内容后重新运行生成器并刷新页面即可，修改 C++ 源码后需要先重新编译。

## 更新内容

文件均使用 UTF-8 编码，放在 `content/` 下。

| 文件 | 写法 |
| --- | --- |
| `config.txt` | 每行一个 `key = value`，以 `#` 开头的行为注释。 |
| `projects.md` | 每个 `## 项目名` 开始一个项目，详见下方示例。 |
| `about.md` | 支持普通 Markdown 段落。`名字：自述` 会把名字和正文一起加入搜索索引，页面只显示正文。 |
| `skills.md` | 用 `## 分组名` 分组，每行写 `- 名称 \| 百分比`。数值在 0 到 100 之间。 |
| `interests.md` | 可选。按 `## 分组名` 和 `- 兴趣名` 记录，已有的百分比会被忽略。 |
| `timeline.md` | 按显示顺序写 `- 时间 \| 标题 \| 描述`。 |
| `avatar.webp`、`wallpaper.jpg` | 头像和壁纸支持 PNG、JPG、JPEG、WebP，头像还支持 GIF。保留文件主名并使用小写扩展名。缺少头像时生成姓名首字 SVG，缺少壁纸时使用底色。 |

### 添加作品

```md
## Freefall-Windows
@ 工具 | Python · Tauri | 用语音操作 Windows 应用 | voice | 已发布 | freefall
基于开源项目 Freefall 的 Windows 增强版，支持语音和文字指令。

- [下载 Windows 版](https://github.com/Moli50249/Freefall-Windows/releases/latest)
- [源码](https://github.com/Moli50249/Freefall-Windows)
```

可选的 `@ ` 行紧跟在标题下一行，依次填写**分类、技术栈、简介、精选插图、状态、固定链接名**。分类自动生成筛选按钮，缺省分类为「其他」。精选插图填 `voice`、`layers` 或 `devices` 时，项目同时出现在精选区和作品索引里。留空的中间字段仍要保留分隔符。没有精选项目时直接显示索引。

建议为新增项目填写唯一的固定链接名，以小写字母开头，只用小写字母、数字和连字符，避开页面保留的 `name`、`title`、`q`。上例的分享链接是 `#project-freefall`，调整展示顺序后仍可使用。未填链接名的项目按相对顺序自动编号为 `#project-1`、`#project-2` 等，保留旧项目的相对顺序即可兼容原链接。

正文支持段落、列表、分隔线、粗体、斜体、行内代码和链接。详情页的源码与预览链接用 Markdown 列表填写。

### 常用配置

| 配置项 | 用途 |
| --- | --- |
| `name`、`brand`、`school`、`location` | 姓名、导航栏站名、学校、所在地。 |
| `title`、`tagline`、`footer` | 身份介绍、首屏短句、页脚文案。 |
| `github`、`email` | GitHub 主页完整地址、联系邮箱。 |
| `accent`、`accent2`、`accent3` | 主题色，使用 `#rgb` 或 `#rrggbb`。生成器为浅色模式生成压暗后的颜色。 |
| `chip_label`、`chip_sub` | 芯片上的文字与副标题。 |
| `motion` | 当前为 `auto`，跟随系统的「减少动态效果」设置。填 `always` 强制开启动效。 |
| `age_gate`、`welcome` | 当前均为 `off`。进场门可设为 `on`，独立的 WELCOME 动画可设为 `auto` 或 `always`。 |
| `gate_btn`、`gate_note`、`gate_accent`、`gate_links` | 进场门的按钮文字、说明、颜色和入口。入口写法见配置文件中的注释。 |
| `domain` | 使用自定义域名时填写主机名，例如 `www.example.com`。有效域名会生成 `CNAME` 文件，仍需配置 Pages 和 DNS。 |

## 修改页面

`src/main.cpp` 处理配置、内容、导航和搜索索引，`src/markdown.cpp` 解析 Markdown，`src/template.cpp` 替换模板占位符。页面资源直接写在 C++ 的原始字符串里。

| 编辑源文件 | 生成文件 | 负责内容 |
| --- | --- | --- |
| `src/web_page.cpp` | `index.html` | 页面结构、插图和对话框 |
| `src/web_style.cpp` | `style.css` | 布局、主题、响应式与打印样式 |
| `src/web_script.cpp` | `site.js` | 导航、项目筛选、搜索、像素工作台 |
| `src/web_fx.cpp` | `fx.js` | 像素夜景、芯片、可选进场动效 |
| `src/web_battle.cpp`、`src/boss_art.hpp` | `battle.js`、`style.css` | 按需加载的战斗逻辑、像素场景、效果音和战斗样式 |
| `src/web_new_year.cpp`、`src/new_year_*.hpp` | `new-year-2027.js` | 元旦礼盒、海港夜景与烟花，加载日期由 `src/web_page.cpp` 控制 |

## 发布到 GitHub Pages

在仓库的 **Settings → Pages → Build and deployment → Source** 中选择一种方式。以下示例使用仓库根目录的 `ssg`，使用 CMake 时换成相应可执行文件的路径。

**从分支发布**。选择 **Deploy from a branch**，指定 `main` 和 `/(root)`。在仓库根目录运行 `./ssg content .`，检查改动后将源文件和根目录生成的站点文件一并提交并推送到 `main`。直接编辑生成文件会在下次构建时被覆盖。

**使用 GitHub Actions**。选择 **GitHub Actions**。[部署工作流](.github/workflows/deploy.yml) 在推送到 `main` 或手动触发时编译生成器，运行 `./ssg content dist`，只上传并发布 `dist/`。该目录已由 Git 忽略。
