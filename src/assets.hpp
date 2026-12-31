// 页面资源定义在 src/web_*.cpp 的原始字符串中。
// 生成器替换 HTML 和 CSS 中的占位符，再将资源写入指定输出目录。

#ifndef SSG_ASSETS_HPP
#define SSG_ASSETS_HPP

#include <string>

namespace ssg {

// web_page.cpp → index.html，页面结构、SVG 插图和对话框。
std::string webPageHtml();

// web_style.cpp → style.css，主题色、响应式布局和打印样式。
std::string webStyleCss();

// web_script.cpp → site.js，导航、搜索、项目筛选与详情、像素工作台。
std::string webScriptJs();

// web_fx.cpp → fx.js，像素夜景、芯片和可选进场动效。
std::string webFxJs();

// 像素工作台内的小游戏。战斗脚本只在点开游戏时下载。
std::string battleJs();
std::string battleCss();

// 仅在 2027 年元旦下载的礼盒和烟花。
std::string newYearJs();

}  // namespace ssg

#endif  // SSG_ASSETS_HPP
