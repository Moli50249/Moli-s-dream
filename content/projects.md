# 项目名下可加一行 @ 分类 | 技术栈 | 简介 | 精选插图 | 状态 | 固定链接名

## Freefall-Windows
@ 工具 | Python · Tauri | 用语音操作 Windows 应用 | voice | 已发布 | freefall
这是我在开源项目 **Freefall** 的 Windows 版本上继续开发的桌面助手。遇到不熟悉的应用，可以让它指出按钮在哪里，也可以用语音或文字给它下达操作指令。

第一次试用时，打开一份空白记事本，在「接管」模式下只共享记事本，输入「本地列出控件」。这条指令会列出窗口里的控件，不用配置云模型。想先看操作计划，可以配置视觉模型后切到「演练」模式。

- [下载 Windows 版](https://github.com/Moli50249/Freefall-Windows/releases/latest)
- [首次运行](https://github.com/Moli50249/Freefall-Windows#首次运行)
- [源码](https://github.com/Moli50249/Freefall-Windows)

## Moli-s-dream
@ 网站 | C++ · Markdown | 从 Markdown 生成个人主页
你现在看到的页面就是这个项目。我用 C++17 写了一个静态站点生成器，在 Markdown 里写一次作品介绍，重新生成页面后，作品索引、站内搜索和像素工作台就会一起更新。

回到主页，按 **/** 搜「小船」，就能找到这条介绍。想亲自开船，点时钟旁的小猫，在工作台打开 **港湾夜战**。除了开火，还可以调频收集三枚信标，和平通关。

- [源码](https://github.com/Moli50249/Moli-s-dream)
- [作品写法](https://github.com/Moli50249/Moli-s-dream/blob/main/content/projects.md)
- [在线预览](https://moli50249.github.io/Moli-s-dream/)

## Toolin
@ 工具 | Kotlin · Rust | 在手机上查看电脑端 Codex 会话 | devices | 预览版
离开电脑后，想查一下 Codex 上次把代码改到了哪里？让 Android 手机和 Windows 电脑连到同一局域网，配对后就能在手机上翻看已有对话，或只读预览项目里的小型文本文件。

浏览历史无需在手机上填写 API Key。选中会话后，电脑端每两秒检查一次已保存的消息，有更新才推送。生成中的文字不会逐字同步，双向收发仍待实测。

- [下载与安装](https://github.com/Moli50249/Unfinished_Toolin#下载)
- [源码](https://github.com/Moli50249/Unfinished_Toolin)
- [功能进度](https://github.com/Moli50249/Unfinished_Toolin/blob/main/IMPLEMENTATION_STATUS.md)

## pc-exe-to-apk
@ 工具 | Electron · WebView | 把 Windows 网页应用移植到 Android
我把一次 Electron 游戏移植的经验整理成了 WorkBuddy 技能包。它能帮你在 Electron 或 CEF 项目里找到网页入口，把能独立运行的页面和资源打包进 Android WebView 工程。

可以先用一个按钮和一张图标跑通示例，点击按钮后文字会变成「点击成功」。工程生成只需 Python，构建 APK 还要准备 Android 工具链。依赖 Windows 原生接口的功能需要单独适配。

- [最小示例](https://github.com/Moli50249/pc-exe-to-apk#最小示例)
- [源码](https://github.com/Moli50249/pc-exe-to-apk)

## LePaoStudio
@ 工具 | Python · Tkinter | 在地图上编辑路线并模拟配速
把一条 400 米跑道旋转 15°，周长会变吗？在这个 Windows 桌面编辑器里，可以先旋转整条跑道，再切到自由路线，向外拖动一个节点，比较两次操作对周长的影响。

编辑器支持卫星底图、离线网格和本地路线库。只想了解弧线如何换算成距离，可以直接跑 Python 几何测试，无需模拟器或账号。模拟数据仅供学习和测试，不用于真实运动成绩。

- [本地路线练习](https://github.com/Moli50249/LePaoStudio#本地路线练习)
- [源码](https://github.com/Moli50249/LePaoStudio)

## Only-play
@ 游戏 | Python | 在命令行里玩猜数字
一个只用 Python 标准库写的命令行小游戏。电脑从 1 到 100 里随机选一个整数，你来猜。猜大了还是小了，终端会给提示。输错格式或超出范围都不计次数。

试试 **七次以内猜中**。第一步猜 50，如果提示「大了」，下一步就猜 1 到 49 的中点 25。每次把剩下的范围缩小一半，这就是二分查找。

- [运行方法](https://github.com/Moli50249/Only-play#开始游戏)
- [源码](https://github.com/Moli50249/Only-play)
