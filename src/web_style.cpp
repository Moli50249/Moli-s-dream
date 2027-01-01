// 页面主题、布局与交互状态。进场特效样式独立保留，便于按配置开关。
#include "assets.hpp"

namespace ssg {
namespace {
const char* kBase = R"CSS(/* 由 src/web_style.cpp 生成 */
:root {
  color-scheme:dark;
  --bg:#13141c; --panel:#1c1e28; --text:#f9f3ed; --muted:#bcb7b9; --edge:#34353f;
  --accent:{{accent}}; --secondary:{{accent2}}; --teal:{{accent3}};
  --gold:color-mix(in srgb,{{accent}} 67%,#ffead6);
  --on-gold:{{on_accent}}; --wallpaper:{{wallpaper_css}};
  --gate-bg:#393940; --gate-accent:{{gate_accent}}; --gate-on-accent:{{gate_on_accent}};
  --chip-line:#5d568b; --chip-pin:#ac8dc4; --chip-glow:#ffdaac;
  --bar:0px; --rail-width:clamp(196px,15.5vw,218px); --mono:Consolas,"Courier New",monospace;
}
[data-theme=light] {
  color-scheme:light;
  --bg:#faf8f5; --panel:#fff; --text:#26232a; --muted:#685f60; --edge:#e7e1db;
  --accent:{{accent_light}}; --secondary:{{accent2_light}}; --teal:{{accent3_light}};
}
* {box-sizing:border-box}
html {scroll-padding-top:calc(var(--bar) + 14px);scroll-behavior:smooth}
html.ny-wait {background:#101531}
html.ny-wait body {visibility:hidden}
body {margin:0;background:var(--bg);color:var(--text);font:1rem/1.75 "Segoe UI","PingFang SC","Microsoft YaHei",sans-serif}
h1,h2,h3,h4,p,ul,ol {margin:0}
h1,h2,h3,h4 {line-height:1.25;text-wrap:balance}
h2 {font-size:clamp(1.5rem,2vw,1.88rem);letter-spacing:-.035em}
button,a,input {font:inherit;color:inherit}
a {text-decoration:none}
button {border:0;padding:0;background:none}
button,a {cursor:pointer;touch-action:manipulation;transition:color .18s,background-color .18s,transform .18s,border-color .18s}
button {min-height:44px;display:inline-flex;align-items:center;justify-content:center;gap:8px}
input {min-width:0}
:focus-visible {outline:3px solid #639be9;outline-offset:4px}
[hidden],html:not(.ready) .js {display:none!important}
.symbols {position:absolute;overflow:hidden}
.sr-only {position:absolute;width:1px;height:1px;overflow:hidden;clip-path:inset(50%)}
svg:not(.art,.symbols) {width:1.25rem;height:1.25rem;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linejoin:round;stroke-linecap:round;flex:none}
.wrap {width:min(1140px,86%);margin-inline:auto}
.skip {position:absolute;top:-100px;left:10px;padding:8px 16px;background:var(--panel);z-index:60}
.skip:focus {top:10px}

/* 侧栏和窄屏抽屉共用导航 */
.shell {margin-inline-start:var(--rail-width)}
#header {position:fixed;inset:0 auto 0 0;width:var(--rail-width);z-index:30;border-right:1px solid var(--edge);background:var(--panel)}
.bar,.brand,#nav a,.heading,.eyebrow,.cta,.cta a,.tech,.more,.filter-line,.filters,label,.dialog-top,footer,.stats,.stats li {display:flex;align-items:center}
.bar.wrap {width:100%;height:100%;flex-direction:column;align-items:stretch;padding:28px 15px 16px;overflow:auto;scrollbar-width:thin;overscroll-behavior:contain}
.brand {gap:10px;font:700 1.12rem/1.1 Georgia,"Times New Roman",serif;letter-spacing:-.04em}
.brand img {border-radius:50%;object-fit:cover;box-shadow:0 0 0 2px var(--panel),0 0 0 3px var(--edge)}
.bar>.brand {padding-left:5px;margin-bottom:29px;min-height:44px}
.bar>.brand img {width:36px;height:36px}
@media (min-width:961px) and (max-width:1360px) {
  .bar>.brand {font-size:1rem;gap:8px;padding-left:3px}
  .bar>.brand img {width:32px;height:32px}
}
#search-open {gap:9px;justify-content:start;padding:0 11px;color:var(--muted);background:var(--bg);border:1px solid var(--edge);border-radius:12px;font-size:.89rem}
#search-open kbd {margin-left:auto;color:var(--muted);border:1px solid var(--edge);background:var(--panel);border-radius:5px;padding:1px 6px;font: .8rem/1.4 var(--mono)}
#search-open:hover {border-color:var(--accent);color:var(--accent)}
#rail {flex:1}
#nav {display:grid;gap:5px;margin-top:24px}
#nav a,#theme-btn {border-radius:12px;padding:0 14px;min-height:46px;gap:14px;font-size:.95rem;font-weight:500;justify-content:start;color:var(--muted)}
#nav a svg,#theme-btn svg,#search-open svg {width:18px;height:18px}
#nav a:hover,#theme-btn:hover {background:var(--bg);color:var(--text)}
#nav a[aria-current] {color:var(--accent);background:color-mix(in srgb,var(--gold) 15%,var(--panel));font-weight:650}
[data-theme=light] #nav a[aria-current] {background:color-mix(in srgb,var(--gold) 35%,var(--panel))}
#nav a[aria-current]::after {content:"";display:block;width:6px;height:6px;border-radius:50%;background:currentColor;margin-left:auto}
@media (min-width:961px) {
  #theme-btn {position:relative;margin-top:21px}
  #theme-btn::before {content:"";position:absolute;top:-10px;inset-inline:5px;height:1px;background:var(--edge)}
}
#menu,.dialog-top button {width:44px;border-radius:50%}
#menu:hover,.dialog-top button:hover {background:color-mix(in srgb,currentColor 12%,transparent)}
#progress {height:2px;position:fixed;top:0;inset-inline:var(--rail-width) 0;transform-origin:left;transform:scaleX(0);background:linear-gradient(90deg,var(--secondary),var(--gold))}
#menu,[data-theme=light] .dark-only,[data-theme=dark] .light-only {display:none}
#drawer {margin:0;width:min(286px,86vw);max-width:none;max-height:none;height:100%;height:100dvh;border:none;border-radius:0;background:var(--panel);padding:max(18px,env(safe-area-inset-top)) 19px max(20px,env(safe-area-inset-bottom));overscroll-behavior:contain}
#drawer[open] {display:flex;flex-direction:column;animation:slide-in .21s ease-out}
#drawer .dialog-top {margin-bottom:0}
#drawer #nav {margin-top:20px}
@keyframes slide-in {from {transform:translateX(-100%)}}

/* 保证两种主题都能看清封面文字，给右侧人物留出空间 */
.hero {color:#fffaf5;isolation:isolate;position:relative;background:#262334;overflow:hidden}
.hero::before,.hero::after {content:"";position:absolute;inset:0;z-index:-1}
.hero::before {background:var(--wallpaper) center 51%/cover no-repeat}
.hero::after {background:linear-gradient(90deg,#131321ed 0%,#171627c2 24%,#201a2b88 46%,#22131a05 69%),
    linear-gradient(180deg,#161321c9 0%,#19152024 36%,#25152809 55%,#120e21a8 100%)}
.hero .wrap {position:relative;padding:calc(var(--bar) + clamp(80px,6.5vw,126px)) 0 clamp(80px,6.5vw,126px)}
.eyebrow {gap:12px;font-size:.94rem;color:#ffe1b5;font-weight:500;letter-spacing:.045em}
.eyebrow svg {width:23px;height:23px}
.eyebrow i,.badge::before {width:4px;height:4px;border-radius:50%;background:currentColor}
.hero h1 {font-size:clamp(3rem,calc((100vw - var(--rail-width)) * .056),5.1rem);font-weight:800;letter-spacing:-.055em;margin:14px 0;line-height:1.23}
.hero h1 span {color:#ffda9e;margin-left:.075em}
.hero p {font-size:clamp(1.06rem,1.4vw,1.26rem);letter-spacing:.025em;color:#fff4eb}
.cta {gap:14px;margin-top:34px;font-size:.965rem;font-weight:600}
.cta a,.cat {gap:10px;background:#1c162566;backdrop-filter:blur(8px);border:1px solid #ffffff61;border-radius:50px}
.cta a {min-height:49px;justify-content:center;padding:0 24px}
.cta svg {width:18px;height:18px}
.cta a:hover {background:#ffffff30;transform:translateY(-2px);border-color:#fffc}
.cta .primary {background:var(--gold);border-color:transparent;color:var(--on-gold);padding-inline:27px}
.cta .primary:hover {background:color-mix(in srgb,var(--gold) 85%,white)}
.cat {position:absolute;bottom:23px;right:0;max-width:100%;padding:6px 16px 6px 13px;gap:10px;background:#21192bc2;color:#fff7ed;border-color:#ffddaa54;font-size:.9rem;line-height:1.4}
.cat:hover {background:#21192be0;transform:translateY(-2px);border-color:#ffda9eb3}
.cat .clock {padding-left:12px;border-left:1px solid #ffebcf47;font:600 .95rem/1 var(--mono);letter-spacing:.05em;color:#ffda9e}
[data-desk] svg:not(.art) {width:25px;height:20px}
#core [data-desk] {width:44px;border-radius:50%}
#core [data-desk] svg {width:30px;height:24px}
#core [data-desk]:hover {background:color-mix(in srgb,var(--gold) 16%,transparent)}
.cat-nap [data-desk]:not(:hover,:focus-visible) {--cat-eyes:transparent;--cat-lids:#382c32}
[data-desk]:is(:hover,:focus-visible) svg {animation:hop .5s ease}
@keyframes hop {50% {transform:translateY(-6px) rotate(-8deg)}}

/* 精选卡片和作品索引 */
.content>section {padding-block:44px 52px;border-bottom:1px solid var(--edge)}
.content>section:last-child {border:none}
.heading {justify-content:space-between;gap:12px;margin-bottom:23px}
.heading>span,.heading button,.filter-line {color:var(--muted);font-size:.92rem}
.heading button:hover,.more,.details a,.stats b,#results a:hover,footer a:hover,#empty button {color:var(--accent)}
.heading button svg,.more svg {width:18px;height:18px;transition:transform .2s}
#see-all:hover svg,.feature:hover .more svg {transform:translateX(4px)}
#see-all[aria-expanded=true] {flex-direction:row-reverse}
#see-all[aria-expanded=true] svg {transform:rotate(180deg)}
.features,.groups {display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:24px}
.feature {
  --tone:light-dark(#9b4b17,#ffcb8b);--tint:light-dark(#ffe3bc,#674134);
  position:relative;isolation:isolate;padding:clamp(24px,2.25vw,34px);border-radius:20px;overflow:hidden;
  border:1px solid color-mix(in srgb,var(--tone) 20%,var(--bg));
  background:linear-gradient(115deg,var(--panel) 14%,color-mix(in srgb,var(--panel) 70%,var(--tint)) 50%,var(--tint) 115%);
  transition:transform .24s,box-shadow .24s
}
.feature.devices {--tone:light-dark(#345c91,#a3d4ff);--tint:light-dark(#c8e0fc,#263f62)}
.feature::before {content:"";position:absolute;inset:0;z-index:-1;background:radial-gradient(var(--tone) .85px,transparent 1px) 0 0/13px 13px;opacity:.22;mask-image:linear-gradient(95deg,transparent 47%,#000)}
.feature:hover {transform:translateY(-4px);box-shadow:0 12px 28px -16px color-mix(in srgb,var(--tone) 40%,transparent)}
.feature h3 {font-size:clamp(1.6rem,2.2vw,2.1rem);letter-spacing:-.045em;line-height:1.18;margin:16px 0 6px;max-width:65%;overflow-wrap:anywhere}
.tech {font:600 .91rem/1.5 var(--mono);color:var(--tone,var(--muted));gap:12px;flex-wrap:wrap}
.badge {color:light-dark(#30624b,#90eabb);font:500 .81rem/1.6 "Microsoft YaHei",sans-serif;display:inline-flex;gap:6px;align-items:center;vertical-align:middle;white-space:nowrap}
.badge::before {content:"";width:6px;height:6px}
.feature p {color:var(--muted);font-size:.97rem;max-width:61%}
.more {color:var(--tone);font-size:.92rem;gap:8px;font-weight:600;margin-top:25px}
.art {position:absolute;right:2%;top:50%;width:41%;height:auto;transform:translateY(-50%);z-index:-1;color:var(--tone);transition:transform .34s}
.feature:hover .art {transform:translateY(-53%) scale(1.035)}
.filter-line {justify-content:space-between;gap:12px;margin-bottom:12px;flex-wrap:wrap}
.filters {gap:14px;flex-wrap:wrap}
.filters button {padding:0 10px;border-bottom:2px solid transparent}
.filters button:is(:hover,[aria-pressed=true]) {color:var(--accent);border-color:currentColor}
.filters button[aria-pressed=true] {font-weight:700}
label {gap:10px;padding:0 14px;border:1px solid var(--edge);background:var(--panel);border-radius:12px;min-height:46px;color:var(--muted)}
label:focus-within {border-color:var(--accent)}
input[type=search] {background:none;border:none;flex:1;color:var(--text);font-size:1rem;outline:none}
.project {border-top:1px solid var(--edge);overflow-wrap:anywhere}
.project h3 a {display:grid;grid-template-columns:1fr 1.5fr .85fr auto;gap:16px;align-items:center;padding:23px 12px}
.project h3 a:hover {background:var(--panel);color:var(--accent)}
.project-name .badge {margin-left:12px}
.desc {font-size:1rem;color:var(--muted);font-weight:400;line-height:1.55}
.project .tech {justify-self:end}
#empty {text-align:center;padding:40px 0}
.ready .project .details {display:none}
.details {overflow-wrap:anywhere;line-height:1.9;margin:18px 0 10px}
.details p + p {margin-top:.75em}
.details ul {display:flex;flex-wrap:wrap;gap:12px;margin-top:22px;padding:0;list-style:none}
.details a {display:inline-flex;align-items:center;justify-content:center;border:1px solid var(--edge);border-radius:24px;padding:6px 24px;min-height:46px;font-weight:600}
.details li:first-child a {background:var(--gold);color:var(--on-gold);border:0}
.details a:hover {transform:translateY(-2px)}
)CSS";

const char* kCssGate = R"CSS(/* ============================================================
   进场门：仿图 1 的"封面页"——暗灰底、海报轮播、圆点、橙色确认按钮。
   门只是浮在正文之上的一层覆盖，正文始终完整存在于 HTML 里，
   所以搜索引擎和链接分享的预览照样能抓到内容；JS 不可用时门不显示。
   ============================================================ */

.gate-on .shell { visibility: hidden; }

#gate {
  display: none;
  position: fixed;
  inset: 0;
  z-index: 80;
  overflow-y: auto;
  overscroll-behavior: contain;
  background: var(--gate-bg);
  color: #f2f2f2;
}
.gate-on #gate { display: block; }

/* 暗底上的细网格，缓慢漂移 */
#gate::before {
  content: "";
  position: fixed;
  inset: -50px;
  pointer-events: none;
  opacity: .5;
  background-image:
    linear-gradient(rgba(255, 255, 255, .05) 1px, transparent 1px),
    linear-gradient(90deg, rgba(255, 255, 255, .05) 1px, transparent 1px);
  background-size: 46px 46px;
  mask-image: radial-gradient(60% 60% at 50% 45%, #000 20%, transparent 74%);
  -webkit-mask-image: radial-gradient(60% 60% at 50% 45%, #000 20%, transparent 74%);
  animation: drift 22s linear infinite;
}
@keyframes drift { to { background-position: 46px 46px, 46px 46px } }

.gate-stage {
  position: relative;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  min-height: 100%;
  width: min(520px, 100%);
  margin: 0 auto;
  padding: clamp(18px, 4vh, 44px) 18px calc(30px + env(safe-area-inset-bottom));
  text-align: center;
}

/* ---- 轮播 ---- */
.gate-slides {
  position: relative;
  width: 100%;
  aspect-ratio: 4 / 5;
  max-height: 62vh;
  border-radius: 10px;
  overflow: hidden;
  background: #15161a;
  box-shadow: 0 26px 70px -22px rgba(0, 0, 0, .85);
}
.gate-slide {
  position: absolute;
  inset: 0;
  margin: 0;
  opacity: 0;
  will-change: opacity, transform;
}
.gate-slide.is-on { opacity: 1; }

/* 封面那一屏：上面是海报，下面是像素横条，两块各占各的位置，不互相盖 */
.gate-slide.is-cover { display: flex; flex-direction: column; }
.gate-slide.is-cover .gate-poster { position: relative; flex: 1 1 auto; min-height: 0; }

.gate-poster { position: absolute; inset: 0; }
.gate-poster img { width: 100%; height: 100%; object-fit: cover; display: block; }
.gate-poster::after {
  content: "";
  position: absolute;
  inset: 0;
  background: linear-gradient(180deg, rgba(0, 0, 0, .34) 0%, transparent 34%, rgba(0, 0, 0, .58) 100%);
}

/* 欢迎牌：白底粉字，压在封面下缘（图 1 的那块牌子）。
   字用实色 + 8 向白色描边，不用 background-clip:text —— 那个在部分浏览器上
   会和 text-shadow 打架，字会整块消失。 */
.gate-plaque {
  position: absolute;
  left: 50%;
  bottom: 8%;
  z-index: 2;
  transform: translateX(-50%);
  max-width: 92%;
  padding: 6px 26px 10px;
  border-radius: 16px;
  background: #fff;
  border: 4px solid #ffd7e5;
  box-shadow: 0 14px 34px -10px rgba(255, 45, 111, .55);
}
.gate-plaque i {
  display: block;
  font-style: normal;
  font-size: 12.5px;
  font-weight: 800;
  letter-spacing: .34em;
  color: #ff2d6f;
  text-indent: .34em;
}
.gate-plaque b {
  display: block;
  font-size: clamp(26px, 8vw, 42px);
  font-weight: 900;
  letter-spacing: .02em;
  line-height: 1.2;
  color: #ff2d6f;
  text-shadow:
    -3px -3px 0 #fff, 3px -3px 0 #fff, -3px 3px 0 #fff, 3px 3px 0 #fff,
    0 -3px 0 #fff, 0 3px 0 #fff, -3px 0 0 #fff, 3px 0 0 #fff,
    0 5px 0 #ffc2d8, 0 8px 16px rgba(255, 45, 111, .35);
}
/* 牌子左右两朵像素小花 */
.gate-plaque::before,
.gate-plaque::after {
  content: "";
  position: absolute;
  top: -12px;
  width: 26px; height: 26px;
  background:
    radial-gradient(circle at 50% 50%, #ffe9f2 0 26%, transparent 27%),
    radial-gradient(circle at 50% 12%, #ff86ac 0 26%, transparent 27%),
    radial-gradient(circle at 12% 50%, #ff86ac 0 26%, transparent 27%),
    radial-gradient(circle at 88% 50%, #ff86ac 0 26%, transparent 27%),
    radial-gradient(circle at 50% 88%, #ff86ac 0 26%, transparent 27%);
}
.gate-plaque::before { left: -14px }
.gate-plaque::after { right: -14px }

/* 封面下方的横条：像素吉祥物 + 标题（图 1 的 "禁漫發佈頁" 那条）。
   它是封面的兄弟节点而不是浮在上面，所以永远不挡牌子。 */
.gate-strip {
  position: relative;
  flex: none;
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 7px 12px;
  border-radius: 0 0 9px 9px;
  background: linear-gradient(90deg, rgba(28, 32, 42, .96), rgba(16, 18, 24, .94));
  border-top: 1px solid rgba(255, 255, 255, .12);
}
/* 像素小人的画布不设尺寸：用位图自己的大小，保证每一格都是整数像素。
   背景已经在生成器里裁掉了，所以这里用 drop-shadow（跟着图形轮廓走），
   而不是 box-shadow（会画出一个方块影子） */
.gate-strip canvas {
  flex: none;
  filter: drop-shadow(0 3px 7px rgba(0, 0, 0, .75));
  image-rendering: pixelated;
  image-rendering: crisp-edges;
}
.gate-strip b {
  font-size: clamp(15px, 4.2vw, 21px);
  font-weight: 900;
  letter-spacing: .05em;
  color: #ffb03a;
  text-shadow: 2px 2px 0 #7a3200, 4px 4px 0 rgba(0, 0, 0, .4);
}
.gate-strip span {
  margin-left: auto;
  font-size: 10.5px;
  letter-spacing: .18em;
  color: rgba(255, 255, 255, .55);
}

/* ---- 其余几屏：卡片式排版 ---- */
.gate-card {
  position: absolute;
  inset: 0;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 14px;
  padding: clamp(22px, 5vw, 40px);
  background:
    radial-gradient(90% 70% at 50% 0%, rgba(255, 176, 58, .12), transparent 62%),
    linear-gradient(160deg, #23262e, #14161c);
}
.gate-face {
  width: clamp(112px, 30vw, 158px);
  height: clamp(112px, 30vw, 158px);
  border-radius: 22px;
  object-fit: cover;
  border: 3px solid rgba(255, 255, 255, .32);
  box-shadow: 0 16px 42px rgba(0, 0, 0, .55);
}
.gate-card h3 {
  margin: 0;
  font-size: clamp(20px, 5.4vw, 27px);
  font-weight: 800;
  letter-spacing: -0.01em;
}
.gate-card p { margin: 0; font-size: 13.5px; line-height: 1.75; color: rgba(255, 255, 255, .72); max-width: 34ch; }
.gate-mini {
  display: flex;
  flex-direction: column;
  gap: 9px;
  width: 100%;
  max-width: 360px;
  text-align: left;
}
.gate-mini div {
  padding: 10px 13px;
  border-radius: 10px;
  border: 1px solid rgba(255, 255, 255, .1);
  background: rgba(255, 255, 255, .045);
  font-size: 12.8px;
  line-height: 1.6;
  color: rgba(255, 255, 255, .78);
}
.gate-mini span {
  display: block;
  font-size: 10.5px;
  letter-spacing: .16em;
  text-transform: uppercase;
  color: #ffb03a;
  margin-bottom: 3px;
}
.gate-contact { display: flex; flex-direction: column; gap: 8px; font-size: 13.5px; }
.gate-contact a { color: #ffd48a; border-bottom: 1px solid rgba(255, 212, 138, .35); }

/* ---- 圆点 + 按钮 ---- */
.gate-dots {
  display: flex;
  justify-content: center;
  gap: 9px;
  margin: 16px 0 15px;
}
.gate-dots button {width:44px}
.gate-dots button::before {
  content:"";
  width: 8px; height: 8px;
  padding: 0;
  border: 0;
  border-radius: 50%;
  background: rgba(255, 255, 255, .3);
  cursor: pointer;
  transition: background .25s, transform .25s;
}
.gate-dots button:hover::before { background: rgba(255, 255, 255, .55); }
.gate-dots button.on::before { background: var(--gate-accent); transform: scale(1.25); }

#gate-btn {
  position: relative;
  overflow: hidden;
  width: 100%;
  max-width: 480px;
  padding: 16px 22px;
  border: 0;
  border-radius: 8px;
  background: var(--gate-accent);
  color: var(--gate-on-accent);
  font: inherit;
  font-size: 16px;
  font-weight: 700;
  letter-spacing: .02em;
  cursor: pointer;
  box-shadow: 0 14px 34px -14px color-mix(in srgb, var(--gate-accent) 85%, transparent);
  transition: transform .18s, filter .2s;
}
#gate-btn:hover { transform: translateY(-2px); filter: brightness(1.06); }
#gate-btn:active { transform: translateY(0); }
.gate-btn-label { position: relative; z-index: 2; }
.gate-btn-fill {
  position: absolute;
  top: 0; bottom: 0; left: -60%;
  width: 45%;
  z-index: 1;
  background: linear-gradient(100deg, transparent, rgba(255, 255, 255, .6), transparent);
  transform: skewX(-18deg);
}
#gate-btn.pressed .gate-btn-fill { animation: sweep .5s ease-out; }
@keyframes sweep { to { left: 125% } }

.gate-note { margin: 13px 0 0; font-size: 12.5px; color: rgba(255, 255, 255, .5); }

.gate-links {
  display: grid;
  grid-template-columns: repeat(3, minmax(0, 1fr));
  gap: 9px;
  width: 100%;
  max-width: 480px;
  margin-top: 26px;
}
.gate-links a {
  display: flex;
  align-items: center;
  justify-content: center;
  min-height: 46px;
  padding: 9px 7px;
  border: 1px solid rgba(255, 255, 255, .14);
  border-radius: 9px;
  background: rgba(255, 255, 255, .05);
  font-size: 13px;
  font-weight: 600;
  text-align: center;
  transition: transform .16s, border-color .2s, background .2s, color .2s;
}
.gate-links a:hover {
  transform: translateY(-2px);
  border-color: var(--gate-accent);
  color: #ffd48a;
  background: rgba(255, 176, 58, .1);
}

#gate.out { animation: gateOut .42s ease forwards; }
@keyframes gateOut { to { opacity: 0; visibility: hidden } }

/* ============================================================
   WELCOME：进门后的赛博像素加载动画
   文字由 fx.js 在低分辨率画布上画完再整数倍放大（真方块像素），
   这里负责底噪：网格、扫描线、辉光、进度条与启动日志。
   ============================================================ */

#welcome {
  position: fixed;
  inset: 0;
  z-index: 90;
  display: none;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  background: #04060a;
  overflow: hidden;
}
#welcome.on  { display: flex; animation: wIn .22s ease both; }
#welcome.out { animation: wOut .46s ease forwards; }
@keyframes wIn  { from { opacity: 0 } to { opacity: 1 } }
@keyframes wOut { to { opacity: 0; visibility: hidden } }

#welcome::before {
  content: "";
  position: absolute;
  inset: -60px;
  pointer-events: none;
  background-image:
    linear-gradient(rgba(1, 122, 128, .16) 1px, transparent 1px),
    linear-gradient(90deg, rgba(1, 122, 128, .16) 1px, transparent 1px);
  background-size: 42px 42px;
  mask-image: radial-gradient(58% 58% at 50% 46%, #000 20%, transparent 76%);
  -webkit-mask-image: radial-gradient(58% 58% at 50% 46%, #000 20%, transparent 76%);
  animation: wGrid 18s linear infinite;
}
@keyframes wGrid { to { background-position: 42px 42px } }

#welcome::after {
  content: "";
  position: absolute;
  inset: 0;
  pointer-events: none;
  background:
    radial-gradient(52% 42% at 22% 28%, rgba(1, 122, 128, .3), transparent 68%),
    radial-gradient(52% 42% at 78% 72%, rgba(255, 61, 154, .22), transparent 68%),
    radial-gradient(120% 100% at 50% 50%, transparent 42%, rgba(0, 0, 0, .82) 100%);
}

#welcome-canvas {
  position: relative;
  z-index: 1;
  image-rendering: pixelated;
  image-rendering: crisp-edges;
  filter: drop-shadow(0 0 12px rgba(1, 122, 128, .9))
          drop-shadow(0 0 34px rgba(1, 122, 128, .45));
}

.w-scan {
  position: absolute;
  left: 0; right: 0;
  height: 140px;
  z-index: 2;
  pointer-events: none;
  background: linear-gradient(180deg, transparent, rgba(158, 247, 255, .1), transparent);
  animation: wScan 2.4s linear infinite;
}
@keyframes wScan {
  from { top: -140px }
  to   { top: 100% }
}

.w-hud {
  position: relative;
  z-index: 1;
  margin-top: clamp(18px, 4vh, 40px);
  width: min(430px, 76vw);
  text-align: center;
}
.w-bar {
  height: 8px;
  background: rgba(158, 247, 255, .1);
  border: 1px solid rgba(158, 247, 255, .22);
  overflow: hidden;
}
.w-bar i {
  display: block;
  height: 100%;
  width: 0;
  background: repeating-linear-gradient(90deg, #9ef7ff 0 6px, rgba(158, 247, 255, .25) 6px 10px);
  box-shadow: 0 0 12px rgba(1, 122, 128, .85);
}
.w-log {
  margin-top: 14px;
  min-height: 4.6em;
  font-family: "Cascadia Mono", Consolas, "Courier New", monospace;
  font-size: 11.5px;
  line-height: 1.55;
  letter-spacing: .08em;
  text-align: left;
  white-space: pre-line;
  color: #5fd9e0;
  text-shadow: 0 0 8px rgba(1, 122, 128, .75);
}

/* ============================================================
   动效开关
   页面自己写的关键帧动画默认全部播放（不依赖系统的"减少动态效果"）；
   只有 config.txt 里 motion = auto 时，html 才会带 .motion-auto，
   这时才尊重系统设置。site.js 里的滚动/补间动画同理。
   ============================================================ */

@media (prefers-reduced-motion: reduce) {
  html.motion-auto { scroll-behavior: auto; }
  html.motion-auto *,
  html.motion-auto *::before,
  html.motion-auto *::after {
    animation: none !important;
    transition-duration: .001ms !important;
  }
}

)CSS";

const char* kInside = R"CSS(
/* 个人介绍、技能与生活 */
#about {display:grid;grid-template-columns:27% 1fr;gap:6%;align-items:center}
.portrait {transform:rotate(-3deg);width:95%;margin:auto}
.portrait img {display:block;width:100%;height:auto;aspect-ratio:1.08;object-fit:cover;border:9px solid var(--panel);border-radius:6px;box-shadow:0 4px 20px #291d251a}
.portrait::after {content:"";position:absolute;top:-10px;left:35%;width:30%;height:29px;transform:rotate(8deg);background:#eab87790}
.dlg-who,.skill-group-n {display:none}
.prose,.timeline p {color:var(--muted);line-height:1.85;overflow-wrap:anywhere}
.prose p {margin:9px 0}
.prose strong,.stats b {color:var(--text)}
.stats {list-style:none;gap:clamp(16px,3vw,45px);padding:10px 0 0;font-size:.91rem;color:var(--muted)}
.stats b {font:600 1.4rem/1.2 var(--mono);margin-right:7px}
.groups {gap:6%}
.skill-group h3 {font-size:1.14rem;margin:4px 0 20px}
.skill-head {display:flex;justify-content:space-between;gap:8px;align-items:center;margin:14px 0 7px}
.skill-pct {font: .91rem var(--mono);color:var(--muted)}
.skill-track {height:6px;border-radius:6px;background:var(--edge)}
.skill-fill {height:100%;background:linear-gradient(90deg,var(--accent),var(--secondary));border-radius:inherit;transform-origin:left}
.skill-group:nth-child(even) .skill-fill {background:linear-gradient(90deg,#6b90bb,var(--teal))}
#interests .skill-grid {display:flex;gap:10px;flex-wrap:wrap}
#interests .skill-grid span {border-radius:9px;padding:6px 12px;background:var(--panel);border:1px solid var(--edge);font-size:.94rem}
.timeline {list-style:none;padding:0;display:grid;grid-template-columns:repeat(4,1fr);gap:0}
.timeline li {padding-right:22px}
.t-when {font:.93rem var(--mono);color:var(--muted);padding:8px 0 16px;border-bottom:1px solid var(--edge);margin-right:-22px;position:relative}
.t-when::after {content:"";width:10px;height:10px;position:absolute;bottom:-5px;left:0;background:var(--muted);box-shadow:0 0 0 5px var(--bg);border-radius:50%}
.timeline li:first-child .t-when::after {background:var(--secondary)}
.t-body h4 {margin:23px 0 10px;font-size:1.13rem}
.timeline p {font-size:.965rem}
#core-board {background:#191a30;display:grid;grid-template-columns:36% 64%;align-items:center;color:#feebce;border-radius:19px;overflow:hidden}
.board-hud {padding:28px 0 28px clamp(20px,3vw,44px)}
.spec {display:flex;align-items:center;gap:14px;overflow-wrap:anywhere;padding:5px 0;font:1rem/1.6 var(--mono)}
.spec i {color:#c4b9df;width:58px;flex:none;font: .85rem var(--mono);white-space:nowrap}
.spec b {min-width:0;font-weight:500}
.spec a:hover {text-decoration:underline}
#chip-canvas {width:100%;height:100%;min-height:297px;mask-image:linear-gradient(90deg,transparent,#000 18%)}
footer {justify-content:space-between;border-top:1px solid var(--edge);color:var(--muted);font-size:.9rem;gap:16px;flex-wrap:wrap;padding:28px 0}
footer a {color:var(--text);font-size:1rem;font-weight:600}
#copy {margin-left:10px;color:var(--accent)}
#back-top {position:fixed;z-index:15;right:16px;bottom:18px;display:grid;place-items:center;width:46px;height:46px;border-radius:50%;background:var(--panel);border:1px solid var(--edge);box-shadow:0 3px 14px #0001}
#back-top svg {transform:rotate(-90deg)}
#back-top:hover {color:var(--accent);transform:translateY(-3px)}
[data-k] {scroll-margin-top:10px}
.found {animation:hit 1.8s ease-out}
@keyframes hit {0%,35% {background-color:color-mix(in srgb,var(--gold) 32%,transparent)}}
@keyframes appear {from {opacity:0;transform:translateY(10px)}}

/* 原生对话框负责焦点约束与 Escape */
html:has(dialog[open]),html.gate-on {overflow:hidden}
dialog {border:1px solid var(--edge);color:var(--text);background:var(--bg);width:min(570px,92%);max-height:88dvh;padding:25px 30px;border-radius:20px;box-shadow:0 18px 90px #110d2150;overscroll-behavior:contain}
dialog[open] {animation:appear .18s ease-out}
dialog::backdrop {background:#14111f99;backdrop-filter:blur(6px)}
.dialog-top {justify-content:space-between;gap:8px;margin-bottom:13px}
.dialog-top h2 {font-size:1.55rem;overflow-wrap:anywhere}
.dialog-top button {flex:none;margin-right:-9px}
.meta {color:var(--muted);font-size:.95rem}
#find {margin-top:10dvh;max-height:80dvh}
#results {margin-top:15px;max-height:50dvh;overflow:auto;overscroll-behavior:contain}
#results a {display:flex;align-items:center;justify-content:space-between;padding:10px 12px;gap:12px;font-weight:500;min-height:48px;border-radius:9px;line-height:1.5;overflow-wrap:anywhere}
#results a.active {background:var(--panel);box-shadow:inset 3px 0 var(--accent)}
#results small {white-space:nowrap;color:var(--muted)}
#results p {padding:14px}
#desktop {--edge:#c6badb;--text:#26223b;--muted:#665c7c;--panel:#fffbf6;--accent:#5540a0;width:min(740px,94%);font-family:var(--mono),"Microsoft YaHei";background:radial-gradient(#c9bee6 1px,transparent 1px) 0 0/11px 11px,#efeaff;padding:0 0 25px;border:2px solid #231e39;border-radius:10px}
#desktop .dialog-top {background:#26223b;color:#fffbf5;padding:0 20px;margin:0}
#desktop .dialog-top h2 {font:700 1.07rem var(--mono);display:flex;gap:10px;align-items:center;margin-right:auto}
#desktop time {font-size:.95rem}
.sky {position:relative;isolation:isolate;overflow:hidden;height:190px;color:#fff8e7;background:#433768;display:flex;align-items:center;padding:0 6%}
.sky canvas {position:absolute;z-index:-1;inset:0;width:100%;height:100%;image-rendering:pixelated}
.sky p {text-shadow:3px 3px #2a1f45;font-size:clamp(1.4rem,4vw,2.2rem);font-weight:800}
.sky span {color:#ffd796}
.folders {display:flex;justify-content:space-between;gap:8px;margin:16px 5%;flex-wrap:wrap}
.folders a {display:flex;align-items:center;gap:8px;font-size:.91rem;font-weight:600;justify-content:center;min-height:48px;padding:0 7px}
.folders a svg {width:26px;height:22px}
.folders a:nth-child(2n) svg {filter:hue-rotate(140deg)}
.folders a:nth-child(3n) svg {filter:hue-rotate(275deg)}
.folders a[aria-current],.window {background:#fffaf4;box-shadow:3px 3px #25213d;outline:2px solid #25213d}
.folders a:hover {color:#724bb3}
.window {margin:0 5%;min-height:250px}
.window-head {padding:2px 14px;font-weight:700;background:#b5a6f4;border-bottom:2px solid #25213d}
.files a {padding:7px 15px;display:flex;justify-content:space-between;gap:8px;align-items:center;min-height:44px;border-bottom:1px dashed #c1b5d4;font-size:.95rem}
.files a:hover {background:#f4eeff}
.files small {color:#5d5471;text-align:right}
.files p {padding:13px 16px}
.files .prose p {margin:2px 0;padding-block:6px;font-size:.91rem}

@media (min-width:1900px) {
  .hero::before {background-position:center 48%}
}
@media (max-width:1300px) {
  footer {padding-right:26px}
  .wrap {width:90%}
  .features {gap:17px}
  .art {width:37%;right:1%}
  .feature p {font-size:.9rem;max-width:65%}
  .feature .tech {font-size:.85rem}
  .timeline {grid-template-columns:1fr 1fr;row-gap:24px}
  #core-board {grid-template-columns:42% 58%}
}
@media (min-width:961px) and (max-height:680px) {
  .bar.wrap {padding-block:15px 12px}
  .bar>.brand {margin-bottom:16px}
  #nav {gap:2px;margin-top:15px}
  #nav a,#theme-btn {min-height:44px}
}
@media (max-width:960px) {
  :root {--rail-width:0px;--bar:70px}
  #header {inset:0 0 auto;width:100%;background:none;border:0;color:#fffaf6;transition:background-color .22s,color .22s}
  #header.solid {background:color-mix(in srgb,var(--bg) 96%,transparent);backdrop-filter:blur(16px);color:var(--text);box-shadow:0 1px var(--edge)}
  .bar.wrap {flex-direction:row;align-items:center;width:90%;height:var(--bar);padding:0;overflow:visible;border-bottom:1px solid #fff3}
  .bar>.brand {margin:0 auto 0 0;padding:0}
  .bar>.brand img {box-shadow:0 0 0 1px #fff8}
  #header.solid .bar {border-color:transparent}
  #progress {position:absolute;top:auto;bottom:0}
  #search-open,#theme-btn {padding:0;justify-content:center;width:44px;min-height:44px;border:0;background:none;border-radius:50%;color:inherit;margin:0}
  #search-open:hover,#theme-btn:hover {background:color-mix(in srgb,currentColor 12%,transparent)}
  #search-open span,#search-open kbd,#theme-btn span {display:none}
  #menu {margin-right:-10px}
  .ready #menu {display:flex}
  html:not(.ready) #header {position:static;background:var(--panel);color:var(--text)}
  html:not(.ready) .bar.wrap {display:block;height:auto;padding:8px 0}
  html:not(.ready) #nav {display:flex;flex-wrap:wrap;gap:2px;margin:0}
  html:not(.ready) #nav a {font-size:.88rem;padding:0 8px}
  .hero .wrap {padding-block:calc(var(--bar) + 62px) 74px}
  .cat {bottom:16px}
}
@media (max-width:860px), (min-width:961px) and (max-width:1060px) {
  .hero h1 {font-size:clamp(2.6rem,6.2vw,3.25rem)}
  .cta {font-size:.895rem;gap:10px}
  .cta a,.cta .primary {padding:0 18px}
  .cta a:last-child span {display:none}
  .cta a:last-child {padding:0;width:48px}
  .feature {padding:20px}
  .feature p {max-width:none}
  .art {width:30%;top:31%}
  .feature .tech {gap:7px}
  .feature h3 {max-width:75%}
  #about {grid-template-columns:1fr}
  .portrait {display:none}
  .project h3 a {grid-template-columns:1.1fr 1fr auto}
  .project .tech {display:none}
  .board-hud {padding:20px}
  .spec {font-size:.92rem}
  .spec i {width:54px}
  #core-board {grid-template-columns:1fr 1fr}
  .folders a {flex-direction:column;gap:2px;padding:5px}
}
@media (min-width:701px) and (max-width:760px) {
  .feature h3 {font-size:1.43rem}
}
@media (max-width:700px) {
  :root {--bar:64px}
  .brand {font-size:1.22rem;gap:9px}
  .bar>.brand img {width:33px;height:33px}
  .hero .wrap {padding-top:calc(var(--bar) + 59px);padding-bottom:90px}
  .hero::before {background-position:54% 50%}
  .hero::after {background:linear-gradient(90deg,#131222e8,#1b1729a8 57%,#2016290a 84%),linear-gradient(180deg,#181426c7,transparent 41%,#151428ad)}
  .eyebrow {font-size:.82rem;gap:8px;letter-spacing:.02em}
  .hero h1 {font-size:clamp(2rem,8.9vw,2.8rem);margin:12px 0 10px}
  .hero p {font-size:.955rem;letter-spacing:0}
  .cta {margin-top:26px}
  .cta a,.cta .primary {min-height:45px;padding:0 16px;gap:8px}
  .cta a:last-child {width:45px}
  .cat {padding-inline:12px;gap:8px;font-size:.85rem}
  .cat .clock {padding-left:9px;font-size:.87rem}
  .content>section {padding-block:30px 36px}
  .heading {gap:9px;margin-bottom:14px;flex-wrap:wrap}
  .heading>span,.heading button {font-size:.85rem}
  .features,.groups {grid-template-columns:1fr;gap:16px}
  .feature {padding:19px 20px;border-radius:16px}
  .feature h3 {margin:9px 0 5px;font-size:1.47rem;max-width:68%}
  .feature p {max-width:71%;font-size:.865rem}
  .feature .tech {font-size:.815rem}
  .more {font-size:.84rem;margin-top:13px}
  .art {width:min(35%,180px);top:50%}
  .filter-line label {width:100%}
  .filters {gap:7px}
  .filters button {padding-inline:9px}
  .project h3 a {grid-template-columns:1fr auto;gap:4px 10px;font-size:1.08rem;padding:17px 4px}
  .project h3 svg {grid-column:2;grid-row:1/3}
  .desc {font-size:.9rem}
  .skill-group h3 {margin:10px 0 14px}
  .timeline {grid-template-columns:1fr;gap:0}
  .timeline li {padding:0 0 22px 20px;border-left:1px solid var(--edge);margin-left:5px}
  .timeline li:last-child {padding-bottom:0}
  .t-when {border:0;margin:0;padding:0}
  .t-when::after {bottom:3px;left:-25px}
  .t-body h4 {margin:8px 0}
  #core-board {display:flex;flex-direction:column-reverse}
  .board-hud {width:100%;padding:16px 24px}
  #chip-canvas {min-height:0;height:210px;mask-image:linear-gradient(#000 85%,transparent)}
  footer {padding:24px 0 65px;gap:6px;font-size:.8rem}
  .sky {height:149px}
  .sky canvas {width:130%;left:auto;right:0}
  .folders {display:grid;grid-template-columns:repeat(3,1fr);gap:9px}
  .folders a {flex-direction:row;font-size:.83rem;gap:4px;padding:0}
  .folders a svg {width:20px}
  .files a {font-size:.875rem;padding:8px 10px;flex-wrap:wrap}
  .files small {font-size:.81rem}
  dialog {padding:18px 20px}
  .dialog-top h2 {font-size:1.24rem}
}
@media (min-width:480px) and (max-width:960px) and (max-height:510px) {
  .hero .wrap {padding-top:calc(var(--bar) + 20px)}
  .hero h1 {font-size:2.35rem;margin-block:10px}
  .cta {margin-top:20px}
}
@media screen and (max-width:500px) {
  .details ul {display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
  .details li:first-child:nth-last-child(odd) {grid-column:1/-1}
  .details li a {width:100%;padding:6px 10px}
}
@media (max-width:390px) {
  .brand {font-size:1.08rem;gap:6px}
  .bar>.brand img {width:30px;height:30px}
  .feature {padding-inline:15px}
  .feature p {font-size:.82rem}
  .art {width:31%;right:1%}
  .cta {font-size:.855rem;gap:8px}
  .cta a,.cta .primary {padding-inline:13px}
  .stats {gap:16px;font-size:.8rem}
  .stats b {margin-right:5px}
}
@media (max-width:350px) {
  .hero h1 {font-size:1.86rem}
  .hero p {font-size:.9rem}
  .bar>.brand img {display:none}
  .cta a,.cta .primary {padding-inline:11px}
  .feature h3 {font-size:1.34rem;max-width:73%}
  .art {width:27%;top:41%}
  .feature p {max-width:77%}
  .folders a {flex-direction:column;font-size:.78rem}
}
@media print {
  :root {color-scheme:light;--bg:white;--text:black;--muted:#444;--edge:#ccc;--rail-width:0px}
  #header,.cta,.js,#gate,#welcome,.features,.hero::after,.hero::before,#core,.portrait,dialog {display:none!important}
  html,body {overflow:visible!important}
  .hero,.hero p,.hero h1 span,.eyebrow {color:black;background:white}
  .hero .wrap {padding:15px 0}
  .hero h1 {font-size:2rem}
  .content>section {padding:18px 0}
  .heading {margin-bottom:10px}
  #catalog[hidden],.project[hidden],.ready .project .details,#about {display:block!important}
  .project,.skill-group,.timeline li {break-inside:avoid}
  .project h3 a {padding:9px 0}
  .details {margin:0 0 10px}
  .details a,.details li:first-child a {background:none;padding:0;border:none;min-height:0;color:black}
}
)CSS";
}  // namespace

std::string webStyleCss() {
    return std::string(kBase) + kCssGate + kInside;
}
}  // namespace ssg
