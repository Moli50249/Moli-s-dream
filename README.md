# Moli’s Dream · 莫璃的个人主页

[访问主页](https://moli50249.github.io/Moli-s-dream/) · [全部作品](https://moli50249.github.io/Moli-s-dream/#catalog) · [构建与预览](#构建与预览) · [添加作品](#添加作品)

这里是我的个人主页，也是生成它的 C++17 工具。作品介绍只在 [projects.md](content/projects.md) 里写一次。构建时，生成器把它整理成作品卡片、可搜索的索引和像素工作台里的文件。生成的 HTML、CSS 和 JavaScript 可以直接部署到 GitHub Pages，无需后端或第三方框架。

[![主页预览，左侧是站点目录，右侧是暮色港湾和精选作品](docs/preview.jpg)](https://moli50249.github.io/Moli-s-dream/)

## 逛逛主页

- **按技术找项目**。打开[作品索引](https://moli50249.github.io/Moli-s-dream/#catalog)，在「工具」里搜 `Tauri`，就能找到 [Freefall-Windows](https://moli50249.github.io/Moli-s-dream/#project-freefall) 的下载和首次运行说明。
- **按正文找内容**。在主页按 `/`，输入「小船」，用方向键选中 Moli-s-dream，再按回车打开介绍。搜索也能找到技能、兴趣和经历。
- **找找两只小猫**。点首页右下角的猫猫时钟，或「核心面板」标题旁的小猫，就能打开像素工作台，翻看项目文件或玩[港湾夜战](#彩蛋--港湾夜战)。

首页的猫猫按访客设备的本地时间说早安、提醒吃饭或邀你看晚霞。午休和深夜它会闭眼打盹，鼠标悬停或用键盘聚焦就能叫醒它。要改问候语或分段时间，编辑 [src/web_script.cpp](src/web_script.cpp) 中 `initClock()` 的 `greetings` 列表。每行的第一个数字是结束小时，不含该小时。

## 2027 元旦限定

北京时间 2027 年 1 月 1 日进入首页时，点礼盒或按回车即可拆礼物、看烟花。也可以点「跳过」或按 `Esc`。进入主页后，右下角的「放烟花」可以重复使用。直达作品或章节的链接会跳过礼盒。

活动按访问设备的时钟和北京时间判断。1 月 2 日零点起自动移除开场和按钮，后台标签页恢复显示时也会检查。活动时段外不会请求 `new-year-2027.js`。无需再次部署，来年不会自动重启。

## 彩蛋 · 港湾夜战

在像素工作台点「港湾夜战」载入游戏，选「开始夜航」。每轮先下指令，再操纵小船躲开橙色弹幕和红色光束。选择「开火」时，等游标进入金色区域再发射。也可以选「调频」，在躲避时接住青色菱形，收集三枚信标就能和平通关。受损后有两次修复机会。

- 键盘用方向键或 `WASD` 选指令、移动小船。按空格或 `Z` 确认、发射或开盾。每轮能开一次护盾，持续 1.4 秒。
- 鼠标和触屏都可以点按钮下指令，按住海域拖动小船。
- 按 `P` 暂停或继续。战斗中按 `Esc` 或点击窗口外先暂停，再按 `Esc` 返回工作台。

## 构建与预览

只想查看现成的页面，可以下载仓库后直接打开根目录的 `index.html`。需要修改内容时，先准备 Git 和支持 C++17 的编译器。

```sh
git clone https://github.com/Moli50249/Moli-s-dream.git
cd Moli-s-dream
```

在仓库根目录任选下面一种方法构建。生成器会把页面和本地资源写入 `dist/`。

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

生成器接受 `ssg [内容目录] [输出目录] [--no-gate]`，默认目录为 `content` 和 `dist`。`--no-gate` 只跳过本次生成的进场门，元旦礼盒按日期独立判断。修改内容后重新运行生成器并刷新页面即可，修改 C++ 源码后需要先重新编译。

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

打开 [content/projects.md](content/projects.md)，在末尾新增一条记录。下面节选了现有项目作为格式示例。新增时请换成自己的项目名、固定链接名和网址。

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

重新生成后，打开 `dist/index.html#catalog` 搜索新项目，检查详情和链接，再从像素工作台的项目列表打开同一个项目。若设置了固定链接名，还可以把 `#catalog` 换成 `#project-固定链接名`，确认分享链接能直接打开详情。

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
