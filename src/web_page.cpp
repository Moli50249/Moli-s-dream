// 模板与插图一起内嵌，不依赖外部字体和图标服务。
#include "assets.hpp"

namespace ssg {

std::string webPageHtml() {
    return R"HTML(<!DOCTYPE html>
<html lang="zh-CN" data-theme="dark">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{{name}} · {{title}}</title>
<meta name="description" content="{{school}} · {{tagline}}">
<meta property="og:title" content="{{name}} · {{title}}">
<meta property="og:description" content="{{tagline}}">
<meta property="og:type" content="profile">
<meta property="og:image" content="{{og_image}}">
<meta name="theme-color" content="#211e27">
<link rel="icon" href="favicon.svg" type="image/svg+xml">
<script>
(function () {
  const root = document.documentElement;
  let theme;
  try { theme = localStorage.getItem('theme'); } catch (_) {}
  root.dataset.theme = theme === 'dark' || theme === 'light' ? theme :
      (matchMedia('(prefers-color-scheme: light)').matches ? 'light' : 'dark');
  if ({{gate_enabled}}) root.classList.add('gate-on');
  if (!{{motion_always}}) root.classList.add('motion-auto');
  if ({{welcome_always}}) root.classList.add('welcome-always');

  // 按北京时间判断，活动外不请求任何节日资源。分享链接直达原内容。
  const now = Date.now(), end = Date.parse('2027-01-02T00:00:00+08:00');
  if (now < Date.parse('2027-01-01T00:00:00+08:00') || now >= end) return;
  const event = document.createElement('script');
  event.src = 'new-year-2027.js';
  event.dataset.end = String(end);
  if ((!location.hash || location.hash === '#top') && !root.classList.contains('gate-on')) {
    root.classList.add('ny-wait');
    // 弱网和脚本加载失败时优先进入主页。
    event.onerror = () => root.classList.remove('ny-wait');
    setTimeout(event.onerror, Math.min(2500, end - now));
  }
  document.head.append(event);
})();
</script>
<link rel="stylesheet" href="style.css">
</head>
<body>
<svg width="0" height="0" aria-hidden="true" class="symbols" xmlns="http://www.w3.org/2000/svg">
 <defs>
  <symbol id="arrow" viewBox="0 0 24 24"><path d="M3 12h17m-7-7 7 7-7 7"/></symbol>
  <symbol id="mail" viewBox="0 0 24 24"><rect x="2" y="4" width="20" height="16" rx="3"/><path d="m3 6 9 7 9-7"/></symbol>
  <symbol id="magnify" viewBox="0 0 24 24"><circle cx="10.5" cy="10.5" r="7.5"/><path d="m16 16 5 5"/></symbol>
  <symbol id="sun" viewBox="0 0 24 24"><circle cx="12" cy="12" r="4"/><path d="M12 2v2m0 16v2M2 12h2m16 0h2M5 5l1.5 1.5m11 11L19 19M5 19l1.5-1.5m11-11L19 5"/></symbol>
  <symbol id="moon" viewBox="0 0 24 24"><path d="M21 14.3A9.5 9.5 0 0 1 9.7 3 9.5 9.5 0 1 0 21 14.3Z"/></symbol>
  <symbol id="close" viewBox="0 0 24 24"><path d="m5 5 14 14M19 5 5 19"/></symbol>
  <symbol id="icon-top" viewBox="0 0 24 24"><path d="m3 10 9-7 9 7v9a2 2 0 0 1-2 2h-4v-7H9v7H5a2 2 0 0 1-2-2z"/></symbol>
  <symbol id="icon-projects" viewBox="0 0 24 24"><rect x="3" y="3" width="7" height="7" rx="1.5"/><rect x="14" y="3" width="7" height="7" rx="1.5"/><rect x="3" y="14" width="7" height="7" rx="1.5"/><rect x="14" y="14" width="7" height="7" rx="1.5"/></symbol>
  <symbol id="icon-about" viewBox="0 0 24 24"><circle cx="12" cy="7.5" r="4"/><path d="M4.5 21a7.5 6 0 0 1 15 0"/></symbol>
  <symbol id="icon-skills" viewBox="0 0 24 24"><path d="m7 7-5 5 5 5m10-10 5 5-5 5M14 4l-4 16"/></symbol>
  <symbol id="icon-interests" viewBox="0 0 24 24"><path d="M3 9h14v5a6 6 0 0 1-6 6H9a6 6 0 0 1-6-6zm14 0h1.5a3.5 3.5 0 0 1 0 7h-1.8M6 3v2m4-2v2m4-2v2"/></symbol>
  <symbol id="icon-timeline" viewBox="0 0 24 24"><path d="M3 5v5h5M3.5 10a9 9 0 1 1 1 7M12 7v5l3 2"/></symbol>
  <symbol id="icon-core" viewBox="0 0 24 24"><rect x="5" y="5" width="14" height="14" rx="3"/><path d="M9 9h6v6H9zm0-7v3m6-3v3m-6 14v3m6-3v3M2 9h3m-3 6h3m14-6h3m-3 6h3"/></symbol>
  <symbol id="cat" viewBox="0 0 30 24">
    <g stroke="none" shape-rendering="crispEdges">
      <path fill="#2c2430" d="M2 2h2V0h2v2h2v2h2v2h10V4h2V2h2V0h2v2h2v8h2v10h-2v2h-4v2H6v-2H2v-2H0V10h2z"/>
      <path fill="#ffd494" d="M4 4h2v2h2v2h14V6h2V4h2v8h2v6h-2v2h-4v2H8v-2H4v-2H2v-6h2z"/>
      <path fill="#ee965a" d="M4 6h2v4H4zm20 0h2v4h-2zM11 8h2v3h-2zm6 0h2v3h-2zM4 16h4v2H4zm18 0h4v2h-4z"/>
      <path fill="#382c32" d="M14 16h2v2h-2z"/>
      <path fill="var(--cat-eyes,#382c32)" d="M8 13h2v4H8zm12 0h2v4h-2z"/>
      <path fill="var(--cat-lids,transparent)" d="M7 14h1v1h3v-1h1v2h-1v1H8v-1H7zm11 0h1v1h3v-1h1v2h-1v1h-3v-1h-1z"/>
    </g>
  </symbol>
  <symbol id="folder" viewBox="0 0 30 24">
    <g stroke="none" shape-rendering="crispEdges">
      <path fill="#25223f" d="M0 2h2V0h10v2h2v2h14v2h2v16h-2v2H2v-2H0Z"/>
      <path fill="#ef9959" d="M2 2h10v2h2v2h14v4H2z"/>
      <path fill="#ffdd81" d="M2 10h26v12H2z"/><path fill="#fff6cf" d="M2 10h26v2H4v8H2z"/>
    </g>
  </symbol>
  <linearGradient id="sheet" x2="0.8" y2="1"><stop stop-color="#fffbea"/><stop offset="1" stop-color="#ffc784"/></linearGradient>
  <linearGradient id="copper" x2=".2" y2="1"><stop stop-color="#ffcd79"/><stop offset="1" stop-color="#b35b2e"/></linearGradient>
  <linearGradient id="glass" x2=".9" y2="1"><stop stop-color="#324e83"/><stop offset="1" stop-color="#11233f"/></linearGradient>
  <linearGradient id="metal" x2=".9" y2="1"><stop stop-color="#f6fbff"/><stop offset="1" stop-color="#8cabd8"/></linearGradient>
  <symbol id="art-layers" viewBox="0 0 250 200">
    <g stroke-linejoin="round" stroke-linecap="round">
      <g fill="none" stroke="currentColor" stroke-width="1" opacity=".48">
        <path d="m8 121 109 58 119-63m-217 26 73-39 104 55M11 89 175 177M227 73 46 168" stroke-dasharray="3 5"/>
        <path d="m44 89-17-9V67m180 30 21-11V70m-74 101 14 8h24"/>
        <circle cx="27" cy="64" r="3"/><circle cx="228" cy="67" r="3"/><circle cx="195" cy="179" r="3"/>
      </g>
      <path d="m38 140 86 46 86-46-86-44z" fill="#a75016" opacity=".15"/>
      <g stroke="#97562f" stroke-width="1.6">
        <path d="M41 125v9l83 45 83-45v-9z" fill="url(#copper)"/>
        <path d="m41 125 83 45 83-45-83-44z" fill="url(#sheet)"/>
        <path d="M41 99v9l83 45 83-45v-9z" fill="url(#copper)"/>
        <path d="m41 99 83 45 83-45-83-44z" fill="#ffc07b"/>
        <path d="M41 68v10l83 45 83-45V68Z" fill="url(#copper)"/>
        <path d="m41 68 83 45 83-45-83-44z" fill="url(#sheet)"/>
        <path d="m56 68 68 37 68-37-68-36z" stroke="#fff7de" fill="none"/>
      </g>
      <path d="m110 56-25 7 12 13m46-16 16 13-26 8m4-33-28 39" fill="none" stroke="#88462b" stroke-width="5.5"/>
      <path d="m46 71 77 42 78-42m-144 48 65 35 69-37m-126 27 58 30 60-32" fill="none" stroke="#ffedd4" stroke-width="1.6"/>
      <path d="M64 88v15m118-15v15m-58 19v18m0 16v10" stroke="#ffedc5" stroke-width="2" stroke-dasharray="2 4"/>
      <path d="M188 15q1 15 14 16-13 1-14 16-1-15-14-16 13-1 14-16M35 37q0 8 8 9-8 0-8 8-1-8-9-8 8-1 9-9" fill="#efa75e"/>
    </g>
  </symbol>
  <symbol id="art-voice" viewBox="0 0 250 200">
    <g stroke-linejoin="round" stroke-linecap="round">
      <path d="m13 124 115 62 109-59M26 162l187-84M55 104l142 68" fill="none" stroke="currentColor" opacity=".42" stroke-dasharray="3 5"/>
      <path d="m35 157 132-57 60 25-135 59Z" fill="#ac5c28" opacity=".14"/>
      <g transform="matrix(1 -.32 0 1 46 66)">
        <g stroke="#96522c" stroke-width="1.8">
          <rect x="7" y="5" width="149" height="101" rx="11" fill="url(#copper)"/>
          <rect width="149" height="101" rx="11" fill="url(#sheet)"/>
          <path d="M0 22h149" fill="none"/>
        </g>
        <path d="M11 11h1m9 0h1m9 0h1" stroke="#b56133" stroke-width="5"/>
        <path d="M110 11h27" stroke="#db9157" stroke-width="3"/>
        <rect x="10" y="31" width="129" height="60" rx="6" stroke="#e6a365" fill="#fffae9"/>
        <path d="M23 45h28m8 0h29m-65 10h54m-54 10h35" fill="none" stroke="#f2be85" stroke-width="5"/>
        <rect x="99" y="43" width="29" height="13" rx="4" fill="#ffb765" stroke="#ba6731"/>
        <rect x="-16" y="64" width="119" height="50" rx="13" fill="#c2733c" stroke="#793e2a" stroke-width="2"/>
        <rect x="-20" y="60" width="119" height="50" rx="13" fill="#562e31" stroke="#884629" stroke-width="2"/>
        <rect x="-17" y="63" width="113" height="44" rx="10" fill="none" stroke="#b16b47"/>
        <path d="M-5 83v4m8-9v14m8-20v26m8-18v10m8-15v20m8-26v32m8-23v14m8-19v24m8-17v10m8-15v20m8-14v8m8-6v4" stroke="url(#sheet)" stroke-width="4.5"/>
      </g>
      <path d="m158 87 59 29-22 7 21 29-16 12-21-31-12 19Z" fill="url(#copper)" stroke="#874324" stroke-width="2.5"/>
      <path d="m155 81 59 29-24 9 21 29-13 9-21-30-13 18Z" fill="url(#sheet)" stroke="#874324" stroke-width="2.5"/>
      <path d="m161 89 37 19m-31 29-6-43" fill="none" stroke="#fffcea" stroke-width="3"/>
      <path d="M45 15q1 16 16 17-15 1-16 17-1-16-16-17 15-1 16-17m176 33q0 10 10 10-10 1-10 11-1-10-11-11 10 0 11-10" fill="#eda055"/>
    </g>
  </symbol>
  <symbol id="art-devices" viewBox="0 0 250 200">
    <g stroke-linejoin="round" stroke-linecap="round">
      <path d="m8 124 118 64 118-66M9 96l158 85M228 87 73 170" fill="none" stroke="currentColor" opacity=".4" stroke-dasharray="3 5"/>
      <path d="m22 126 96 58 104-53-100-54Z" fill="#2f497a" opacity=".17"/>
      <g stroke="#375b87" stroke-width="1.6">
        <path d="m72 26 103 41q5 2 5 8v77L66 103V32q0-7 6-6" fill="url(#metal)"/>
        <path d="m66 29 104 42q5 2 5 7v75L60 106V36q0-8 6-7" fill="url(#glass)"/>
        <path d="M68 39 167 79v63l-99-40z" stroke="#6e99ca" fill="#1b3461"/>
        <path d="m60 106 115 47-47 28q-4 2-10 0l-105-49v-6Z" fill="#7d9ac3"/>
        <path d="m60 105 115 48-51 23-111-50z" fill="url(#metal)"/>
        <path d="m63 112 96 40-25 11-94-41z" fill="#476996" stroke="none"/>
        <path d="m80 145 22 9-9 4-22-10z" fill="#7898c3" stroke="none"/>
      </g>
      <g transform="matrix(1 .405 0 1 75 48)" fill="none" stroke-width="3">
        <path d="M4 4h1m6 0h1m6 0h1" stroke="#ffcd8a"/>
        <path d="M4 13h79M5 24l6 5-6 5m12 0h7" stroke="#95d7ff"/>
        <path d="M4 44h36m-36 7h23" stroke="#5a9ed6"/>
        <path d="m51 28 5-5 5 5m-5-5v15m9-5 5 5 5-5m-5 5V23" stroke="#ffdf97"/>
      </g>
      <g transform="matrix(1 -.4 0 1 167 96)" stroke="#395780" stroke-width="1.5">
        <rect width="49" height="92" x="-5" y="-3" rx="8" fill="url(#metal)"/>
        <rect width="49" height="92" rx="8" fill="url(#glass)"/>
        <rect x="4" y="5" width="41" height="82" rx="5" fill="#487ab3" stroke="#88b5e5"/>
        <path d="M19 9h11M20 82h9M13 39h22l-7-7m7 20H13l7 7" fill="none" stroke="#ceefff" stroke-width="3"/>
      </g>
      <path d="M190 49q9-9 19 0m-24-7q14-14 29 0m-18 14q3-4 7 0" fill="none" stroke="#649ed8" stroke-width="3.8"/>
      <path d="M33 54q1 12 12 13-11 1-12 13-1-12-12-13 11-1 12-13" fill="#7ab2e7"/>
    </g>
  </symbol>
 </defs>
</svg>
{{gate}}
{{welcome_layer}}
<div id="top" class="shell">
  <a href="#projects" class="skip">跳到作品</a>
  <header id="header">
    <div class="wrap bar">
      <a class="brand" href="#top"><img src="{{avatar}}" alt="" width="40" height="40">{{brand}}</a>
      <button id="search-open" class="js" aria-label="站内搜索" title="站内搜索 (/)"><svg aria-hidden="true"><use href="#magnify"/></svg><span>站内搜索</span><kbd>/</kbd></button>
      <div id="rail">
        <nav id="nav" aria-label="站点导航">
          <a href="#top">首页</a>
          {{nav}}
          <a href="#core">核心面板</a>
        </nav>
      </div>
      <button id="theme-btn" class="js" aria-label="切换深浅色"><svg class="dark-only" aria-hidden="true"><use href="#sun"/></svg><svg class="light-only" aria-hidden="true"><use href="#moon"/></svg><span class="dark-only">浅色模式</span><span class="light-only">深色模式</span></button>
      <button id="menu" class="js" aria-expanded="false" aria-controls="drawer" aria-haspopup="dialog" aria-label="打开目录"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M3 6h18M3 12h18M3 18h18"/></svg></button>
    </div>
    <div id="progress"></div>
  </header>
  <main>
    <section class="hero">
      <div class="wrap">
        <div class="eyebrow">
          <svg viewBox="0 0 24 24" aria-hidden="true"><path d="M2 17h20M5 21h14M1 13h22M6 13a6 6 0 1 1 12 0M12 1v2M3 5l2 2m16-2-2 2"/></svg>
          {{school}} <i></i> {{location}}
        </div>
        <h1>你好，我是<span>{{name}}</span></h1>
        <p>{{tagline}}</p>
        <div class="cta">
          <a href="#projects" class="primary">浏览作品<svg aria-hidden="true"><use href="#arrow"/></svg></a>
          <a href="{{github}}" target="_blank" rel="noopener">GitHub<svg aria-hidden="true" viewBox="0 0 24 24"><path d="M5 19 19 5M6 5h13v13"/></svg></a>
          <a href="mailto:{{email}}" aria-label="邮件联系我"><svg aria-hidden="true"><use href="#mail"/></svg><span>联系我</span></a>
        </div>
        <button class="cat js" data-desk aria-haspopup="dialog" aria-label="打开像素工作台" aria-describedby="cat-message cat-time">
          <svg aria-hidden="true"><use href="#cat"/></svg>
          <span id="cat-message"></span>
          <time id="cat-time" class="clock"></time>
        </button>
      </div>
    </section>

    <div class="wrap content">
      <section id="projects">
        <div class="heading">
          <h2 id="project-title">精选项目</h2>
          <button class="js" id="see-all" aria-controls="catalog" aria-expanded="false"><span>全部 {{project_count}} 个项目</span><svg aria-hidden="true"><use href="#arrow"/></svg></button>
        </div>
        <div class="features">{{features}}</div>
        <div id="catalog">
          <div class="filter-line js">
            <div class="filters" role="group" aria-label="作品类别">
              <button type="button" aria-pressed="true" data-filter="">全部</button>{{filters}}
            </div>
            <label><svg aria-hidden="true"><use href="#magnify"/></svg><input id="project-q" type="search" placeholder="搜索项目或技术" aria-label="搜索项目或技术"></label>
          </div>
          <div class="rows">{{projects}}</div>
          <p role="status" id="empty" hidden>没有找到匹配的项目。<button id="reset">清除筛选</button></p>
        </div>
      </section>
      <section id="about">
        <div class="portrait"><img src="{{avatar}}" width="310" height="260" alt="{{name}}的晚霞头像" loading="lazy"></div>
        <div>
          <div class="heading"><h2>关于我</h2><span>{{title}}</span></div>
          <div class="prose">{{about}}</div>
          <ul class="stats">{{stats}}</ul>
        </div>
      </section>
      <section id="skills">
        <div class="heading"><h2>技术栈</h2><span>个人熟练度自评</span></div>
        <div class="groups">{{skills}}</div>
      </section>
      <section id="interests">
        <div class="heading"><h2>代码之外</h2></div>
        <div class="groups">{{interests}}</div>
      </section>
      <section id="timeline">
        <div class="heading"><h2>成长经历</h2></div>
        {{timeline}}
      </section>
      <section id="core">
        <div class="heading">
          <h2>核心面板</h2>
          <button data-desk class="js" aria-haspopup="dialog" aria-label="打开像素工作台"><svg aria-hidden="true"><use href="#cat"/></svg></button>
        </div>
        <div id="core-board" data-label="{{chip_label}}" data-sub="{{chip_sub}}">
          <div class="board-hud">{{core_specs}}</div>
          <canvas id="chip-canvas" aria-hidden="true"></canvas>
        </div>
      </section>
    </div>
  </main>
  <footer class="wrap">
    <div><a href="mailto:{{email}}">{{email}}</a> <button id="copy" class="js" aria-live="polite">复制邮箱</button></div>
    <p>© {{year}} {{name}} · {{footer}}</p>
  </footer>
  <a class="js" href="#top" id="back-top" aria-label="回到顶部" hidden><svg><use href="#arrow"/></svg></a>
</div>
<dialog id="drawer" aria-label="站点目录">
  <div class="dialog-top">
    <a class="brand" href="#top"><img src="{{avatar}}" alt="" width="36" height="36">{{brand}}</a>
    <button data-close aria-label="关闭目录"><svg aria-hidden="true"><use href="#close"/></svg></button>
  </div>
</dialog>
<dialog id="find" aria-labelledby="find-title">
  <div class="dialog-top"><h2 id="find-title">站内搜索</h2><button data-close aria-label="关闭搜索"><svg><use href="#close"/></svg></button></div>
  <label><svg aria-hidden="true"><use href="#magnify"/></svg><input id="query" type="search" placeholder="搜作品、技术、兴趣或经历" aria-label="关键词" aria-controls="results" autocomplete="off" autofocus></label>
  <span class="sr-only" role="status" id="result-count"></span>
  <div id="results"></div>
</dialog>
<dialog id="detail" aria-labelledby="project-name">
  <div class="dialog-top"><h2 id="project-name"></h2><button data-close aria-label="关闭详情"><svg><use href="#close"/></svg></button></div>
  <div class="meta"></div>
  <div class="details"></div>
</dialog>
<dialog id="desktop" aria-labelledby="os-title">
  <div class="dialog-top"><h2 id="os-title"><svg><use href="#cat"/></svg>Moli OS</h2><time class="clock"></time><button data-close aria-label="关闭像素工作台"><svg><use href="#close"/></svg></button></div>
  <div class="sky">
    <canvas width="320" height="92" aria-hidden="true"></canvas>
    <div class="desk-intro">
      <p>{{name}}的工作台<span>_</span></p>
      <button id="launch-battle" aria-haspopup="dialog">
        <svg aria-hidden="true" viewBox="0 0 24 24"><path d="M8 6h8c4 0 5 5 6 11 0 3-2 4-4 2l-3-3H9l-3 3c-2 2-4 1-4-2C3 11 4 6 8 6Z"/><path d="M6 11h4m-2-2v4m7-1h.1M18 10h.1"/></svg>
        <span>港湾夜战</span>
        <svg aria-hidden="true" viewBox="0 0 24 24"><path d="m9 6 6 6-6 6"/></svg>
      </button>
    </div>
  </div>
  <nav class="folders" aria-label="像素工作台目录">{{nav}}<a href="#core">核心面板</a></nav>
  <div class="window">
    <div class="window-head"></div>
    <div class="files"></div>
  </div>
</dialog>
<dialog id="battle" aria-labelledby="game-title">
  <div class="game-bar">
    <h2 id="game-title"><svg aria-hidden="true" viewBox="0 0 16 16" fill="none"><path d="M1 8h3V5h2V2h4v3h2v3h3v3h-5v3H6v-3H1Z" fill="currentColor" stroke="none"/></svg>港湾夜战</h2>
    <span id="turn"></span>
    <button id="sound" aria-label="音效" aria-pressed="true" title="音效"><svg viewBox="0 0 24 24"><path d="M3 9h4l5-5v16l-5-5H3Zm13-1a6 6 0 0 1 0 8m3-11a10 10 0 0 1 0 14"/><path class="slash" d="M2 2l20 20"/></svg></button>
    <button id="pause" aria-label="暂停" title="暂停 (P)"><svg viewBox="0 0 24 24"><path d="M8 5v14m8-14v14" stroke-width="4"/></svg></button>
    <button data-close aria-label="退出港湾夜战" title="退出"><svg><use href="#close"/></svg></button>
  </div>
  <div class="game-layout">
    <div class="boss-block">
      <canvas id="guardian" width="360" height="123" aria-label="暮色港口的机械灯塔猫"></canvas>
      <div class="boss-stats">
        <b>潮汐守卫</b>
        <div class="gauge" aria-hidden="true"><i id="boss-fill"></i></div>
        <span id="boss-life"></span>
        <span class="tones">调频 <b id="tuned" aria-live="polite"></b></span>
      </div>
    </div>
    <div class="game-console">
      <div class="sea">
        <canvas id="arena" width="340" height="116" aria-label="战斗海域，方向键或拖动控制小船"></canvas>
        <div class="transmission" aria-live="polite">
          <b id="radio-title"></b>
          <p id="radio-text"></p>
          <small id="radio-sub"></small>
        </div>
        <div id="wave-time"></div>
      </div>
      <div class="crew">
        <b>小船</b>
        <div class="gauge"><i id="player-fill"></i></div>
        <span id="player-life"></span>
        <span id="wave-label"></span>
      </div>
      <div class="orders"></div>
      <p id="tips"></p>
    </div>
  </div>
</dialog>
<script type="application/json" id="site-index">{{index}}</script>
<script src="fx.js"></script>
<script src="site.js"></script>
</body>
</html>
)HTML";
}

}  // namespace ssg
