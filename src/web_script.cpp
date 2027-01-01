// 主题、锚点导航、项目索引、搜索和像素工作台。
#include "assets.hpp"

namespace ssg {

std::string webScriptJs() {
    return std::string(R"JS(/* site.js —— 由 src/web_script.cpp 生成，请改那里 */
(function () {
  "use strict";

  var root = document.documentElement;

  /* ---------------- 基础工具 ---------------- */

  var raf = window.requestAnimationFrame
    ? window.requestAnimationFrame.bind(window)
    : function (fn) { return setTimeout(function () { fn(Date.now()); }, 16); };
  var caf = window.cancelAnimationFrame
    ? window.cancelAnimationFrame.bind(window)
    : clearTimeout;

  function clamp(v, a, b) { return v < a ? a : (v > b ? b : v); }
  var ease = { out: function (t) { return 1 - Math.pow(1 - t, 3); } };

  /* 逐帧补间：dur 毫秒、delay 毫秒，step(进度, 原始进度) 每帧回调。
     返回一个 cancel 函数。全程不用 CSS transition，所以不受系统动效设置影响。 */
  function tween(dur, delay, fn, step, done) {
    var t0 = -1, id = 0, dead = false;
    function frame(now) {
      if (dead) return;
      if (t0 < 0) t0 = now;
      var el = now - t0 - (delay || 0);
      if (el < 0) { id = raf(frame); return; }
      var t = dur > 0 ? clamp(el / dur, 0, 1) : 1;
      step(fn(t), t);
      if (t < 1) id = raf(frame);
      else if (done) done();
    }
    id = raf(frame);
    return function () { dead = true; caf(id); };
  }

  var motionAlways = !root.classList.contains("motion-auto");
  var systemReduce = window.matchMedia
    ? window.matchMedia("(prefers-reduced-motion: reduce)").matches
    : false;
  // 只有显式配置成 motion = auto 时才听系统设置
  var reduced = motionAlways ? false : systemReduce;

  /* ---------------- 进场门 ---------------- */

  // 返回 true 表示"这次确实有门要过"，门过完了才调用 done(target)
  function initGate(done) {
    var gate = document.getElementById("gate");
    if (!gate || !root.classList.contains("gate-on")) return false;

    var slides = Array.prototype.slice.call(gate.querySelectorAll(".gate-slide"));
    var dots = Array.prototype.slice.call(gate.querySelectorAll(".gate-dots button"));
    var cur = 0, auto = 0, alive = true;

    function show(next, dir, instant) {
      next = (next + slides.length) % slides.length;
      if (next === cur && !instant) return;
      var prev = slides[cur];
      var nowS = slides[next];
      dir = dir || 1;
      cur = next;

      dots.forEach(function (d, i) { d.classList.toggle("on", i === cur); });

      slides.forEach(function (s) {
        if (s !== nowS && s !== prev) { s.style.opacity = "0"; s.style.pointerEvents = "none"; }
      });

      nowS.style.pointerEvents = "";
      if (prev !== nowS) prev.style.pointerEvents = "none";

      // 首次调用时 prev 和 nowS 是同一张，别把自己又按回去
      if (instant || reduced) {
        nowS.style.opacity = "1";
        nowS.style.transform = "";
        if (prev !== nowS) {
          prev.style.opacity = "0";
          prev.style.transform = "";
        }
        return;
      }
      tween(430, 0, ease.out, function (k) {
        nowS.style.opacity = String(k);
        nowS.style.transform = "translateX(" + ((1 - k) * dir * 6).toFixed(2) + "%)";
      }, function () { nowS.style.transform = ""; });

      if (prev !== nowS) {
        tween(320, 0, ease.out, function (k) {
          prev.style.opacity = String(1 - k);
          prev.style.transform = "translateX(" + (-k * dir * 6).toFixed(2) + "%)";
        }, function () { prev.style.transform = ""; });
      }
    }

    function tick() {
      if (!alive || reduced) return;
      auto = setTimeout(function () { show(cur + 1, 1); tick(); }, 7000);
    }

    dots.forEach(function (d, i) {
      d.addEventListener("click", function () {
        clearTimeout(auto);
        show(i, i > cur ? 1 : -1);
        tick();
      });
    });

    // 键盘左右切换
    document.addEventListener("keydown", function (e) {
      if (!root.classList.contains("gate-on")) return;
      if (e.key === "ArrowRight") { clearTimeout(auto); show(cur + 1, 1); tick(); }
      if (e.key === "ArrowLeft") { clearTimeout(auto); show(cur - 1, -1); tick(); }
    });

    // 鼠标停在门上的时候不要自动翻页
    gate.addEventListener("pointerenter", function () { clearTimeout(auto); });
    gate.addEventListener("pointerleave", function () { clearTimeout(auto); tick(); });

    // 触摸左右滑动
    var tx = 0;
    gate.addEventListener("touchstart", function (e) {
      tx = e.touches[0].clientX;
      clearTimeout(auto);
    }, { passive: true });
    gate.addEventListener("touchend", function (e) {
      var dx = e.changedTouches[0].clientX - tx;
      if (Math.abs(dx) > 42) show(cur + (dx < 0 ? 1 : -1), dx < 0 ? 1 : -1);
      tick();
    }, { passive: true });

    show(0, 1, true);
    tick();

    function proceed(target) {
      alive = false;
      clearTimeout(auto);
      gate.classList.add("out");
      setTimeout(function () {
        gate.style.display = "none";
        root.classList.remove("gate-on");
        document.body.classList.remove("nav-open");
        done(target);
      }, reduced ? 0 : 400);
    }

    var btn = document.getElementById("gate-btn");
    if (btn) {
      btn.addEventListener("click", function () {
        btn.classList.add("pressed");
        // 按钮上的高光扫过之后再走，动作有先后顺序
        setTimeout(function () { proceed(null); }, reduced ? 0 : 320);
      });
    }

    gate.querySelectorAll(".gate-links a").forEach(function (a) {
      a.addEventListener("click", function (e) {
        var href = a.getAttribute("href") || "";
        if (/^(https?:|mailto:)/i.test(href)) { proceed(null); return; }
        e.preventDefault();
        proceed(href);
      });
    });

    // 直接在门上滚轮也能翻页
    gate.addEventListener("wheel", function (e) {
      if (Math.abs(e.deltaY) < 24) return;
      clearTimeout(auto);
      show(cur + (e.deltaY > 0 ? 1 : -1), e.deltaY > 0 ? 1 : -1);
      tick();
    }, { passive: true });

    return true;
  }

  // 门上的像素吉祥物：点阵由 C++ 给出（见 src/main.cpp 里的字符网格），
  // 这里只负责按调色板上色 + 待机动画。门一显示就要画好，不能等进门之后。
  function paintMascot() {
    var mascot = document.querySelector(".gate-strip canvas");
    var spriteEl = document.getElementById("sprite-data");
    if (!mascot || !spriteEl || !window.FX) return;
    try {
      FX.sprite.paint(mascot, JSON.parse(spriteEl.textContent || "{}"), !reduced);
    } catch (e) { }
  }

  // 进门之后的赛博像素 WELCOME：动画放完再把页面点亮。
  // welcome = always 时就算系统关了动效也照播；welcome = auto 才跟随系统。
  function withWelcome(then) {
    var w = document.getElementById("welcome");
    if (!w || !window.FX || typeof FX.welcome !== "function") { then(); return; }
    if (reduced && !root.classList.contains("welcome-always")) { then(); return; }
    FX.welcome(w, "WELCOME!", then);
  }


  const $ = (selector, el = document) => el.querySelector(selector);
  const all = (selector, el = document) => Array.from(el.querySelectorAll(selector));
  const byId = id => document.getElementById(id);
  const projects = all('.project');
  const header = $('#header');
  const find = $('#find');
  const detail = $('#detail');
  const desk = $('#desktop');
  const drawer = $('#drawer');
  const mobile = matchMedia('(max-width: 960px)');
  const topOffset = () => mobile.matches ? header.offsetHeight : 0;

  function initNav() {
    const nav = all('#nav a');
    const rail = $('#rail');
    const menu = $('#menu');
    const progress = $('#progress');
    const backTop = $('#back-top');
    for (const a of nav) {
      const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
      const use = document.createElementNS(svg.namespaceURI, 'use');
      use.setAttribute('href', '#icon-' + a.hash.slice(1));
      svg.setAttribute('aria-hidden', 'true');
      svg.append(use);
      a.prepend(svg);
    }
    // 两种布局共用同一组导航节点。原生 dialog 管理遮罩、焦点和 Escape。
    function placeRail() {
      drawer.close();
      if (mobile.matches) drawer.append(rail);
      else $('#theme-btn').before(rail);
    }
    mobile.addEventListener('change', placeRail);
    placeRail();
    menu.onclick = () => {
      menu.setAttribute('aria-expanded', 'true');
      drawer.showModal();
      const link = $('#nav [aria-current]') || nav[0];
      link.focus({preventScroll:true});
      link.scrollIntoView({block:'nearest',behavior:'instant'});
    };
    drawer.addEventListener('close', () => menu.setAttribute('aria-expanded', 'false'));
    drawer.addEventListener('click', e => {
      if (e.target.closest('a')) drawer.close();
    }, true);
    let last, scheduled = false;
    function update() {
      scheduled = false;
      const total = root.scrollHeight - innerHeight;
      const top = topOffset() + 55;
      let current = nav[0];
      for (const a of nav) {
        if (byId(a.hash.slice(1)).getBoundingClientRect().top < top) current = a;
      }
      if (total > 0 && scrollY >= total - 2) current = nav[nav.length - 1];
      if (current !== last) {
        last?.removeAttribute('aria-current');
        current?.setAttribute('aria-current', 'location');
        last = current;
      }
      progress.style.transform = 'scaleX(' + clamp(scrollY / Math.max(1, total), 0, 1) + ')';
      header.classList.toggle('solid', scrollY > 28);
      backTop.hidden = scrollY < 540;
    }
    function queue() {
      if (!scheduled) requestAnimationFrame(update);
      scheduled = true;
    }
    addEventListener('scroll', queue, { passive: true });
    addEventListener('resize', queue);
    if ('ResizeObserver' in window) new ResizeObserver(queue).observe(document.body);
    update();

    $('#theme-btn').onclick = () => {
      root.dataset.theme = root.dataset.theme === 'light' ? 'dark' : 'light';
      try { localStorage.setItem('theme', root.dataset.theme); } catch (_) {}
      window.FX?.retheme();
    };
    const copy = $('#copy');
    const mail = $('footer a');
    let restore;
    copy.onclick = async () => {
      try {
        await navigator.clipboard.writeText(mail.textContent);
        copy.textContent = '已复制';
      } catch (_) {
        const range = document.createRange();
        range.selectNodeContents(mail);
        const selection = getSelection();
        selection.removeAllRanges();
        selection.addRange(range);
        copy.textContent = '邮箱已选中，请复制';
      }
      clearTimeout(restore);
      restore = setTimeout(() => { copy.textContent = '复制邮箱'; }, 2700);
    };
  }

  function initClock() {
    // 截止小时（不含）、问候语、是否打盹。与时钟共用访客的本地时间。
    const greetings = [
      [5,  '嘘，港湾睡着了。', true],
      [7,  '早呀，天亮啦！'],
      [9,  '早安，吃早餐了吗？'],
      [11, '上午好，喝口水吧！'],
      [13, '午饭吃什么呀？'],
      [14, '一起眯一会儿？', true],
      [17, '下午好，伸个懒腰～'],
      [19, '陪我看看晚霞吧！'],
      [22, '晚上好，来玩一局？'],
      [24, '夜深了，早点睡！', true]
    ];
    const message = $('#cat-message'), clocks = all('.clock');
    let timer;
    function tick() {
      clearTimeout(timer);
      if (document.hidden) return;
      const now = new Date();
      const [, text, asleep = false] = greetings.find(([until]) => now.getHours() < until);
      if (message.textContent !== text) message.textContent = text;
      root.classList.toggle('cat-nap', asleep);
      const time = now.toLocaleTimeString('zh-CN', {hour:'2-digit', minute:'2-digit', hourCycle:'h23'});
      clocks.forEach(el => {
        el.textContent = time;
        el.dateTime = now.toISOString();
      });
      timer = setTimeout(tick, 60000 - now.getTime() % 60000);
    }
    document.addEventListener('visibilitychange', tick);
    tick();
  }

  function showProject(row) {
    $('#project-name').textContent = row.dataset.k;
    $('.meta', detail).textContent = [row.dataset.category, $('.tech', row).textContent,
        $('.badge', row)?.textContent].filter(Boolean).join('  ·  ');
    $('.details', detail).replaceWith($('.details', row).cloneNode(true));
    detail.showModal();
  }

  function initCatalog() {
    const catalog = $('#catalog'), featured = $('.features'), toggle = $('#see-all');
    const categories = all('.filters button'), field = $('#project-q');
    const showAll = $('span', toggle).textContent;
    let category = '';
    function filter() {
      const q = field.value.trim().toLowerCase();
      let count = 0;
      for (const row of projects) {
        row.hidden = (category && row.dataset.category !== category) ||
            !row.textContent.toLowerCase().includes(q);
        if (!row.hidden) count++;
      }
      $('#empty').hidden = count !== 0;
      for (const btn of categories) btn.setAttribute('aria-pressed', btn.dataset.filter === category);
    }
    function reset() { category = ''; field.value = ''; filter(); }
    function switchView(list) {
      catalog.hidden = !list;
      featured.hidden = list;
      toggle.setAttribute('aria-expanded', list);
      $('span', toggle).textContent = list ? '返回精选' : showAll;
      $('#project-title').textContent = list ? '作品索引' : '精选项目';
      reset();
    }
    field.oninput = filter;
    $('#reset').onclick = () => { reset(); field.focus(); };
    for (const btn of categories) btn.onclick = () => { category = btn.dataset.filter; filter(); };
    toggle.hidden = !featured.children.length;
    switchView(toggle.hidden || location.hash === '#catalog');
    toggle.onclick = () => {
      switchView(catalog.hidden);
      if ($('#projects').getBoundingClientRect().top < topOffset()) $('#projects').scrollIntoView();
    };
    document.addEventListener('click', e => {
      const link = e.target.closest('a[href^="#project-"]');
      if (e.defaultPrevented || !link || e.metaKey || e.ctrlKey || e.shiftKey || e.altKey) return;
      const row = byId(link.hash.slice(1));
      if (row) { e.preventDefault(); showProject(row); }
    });
    // 独立打开项目锚点时，定位到它所在的列表。
    function deepLink() {
      const row = byId(location.hash.slice(1));
      if (row?.matches('.project')) {
        switchView(true);
        row.scrollIntoView({block:'center',behavior:'instant'});
        showProject(row);
      } else if (row === catalog) switchView(true);
    }
    addEventListener('hashchange', deepLink);
    deepLink();
  }

  function jump(target) {
    if (!target) return;
    if (target.matches('.project')) { showProject(target); return; }
    const section = target.closest('section');
    if (section && section.id) location.hash = section.id;
    target.tabIndex = -1;
    target.focus({preventScroll:true});
    target.scrollIntoView({block:target === section ? 'start' : 'center'});
    target.classList.remove('found');
    requestAnimationFrame(() => target.classList.add('found'));
  }

  function initSearch() {
    const box = $('#query'), results = $('#results');
    const index = JSON.parse($('#site-index').textContent);
    for (const item of index) {
      const section = byId(item.s);
      item.node = all('[data-k]', section).find(n => n.dataset.k === item.label) || section;
      item.text = [item.kind, item.label, item.t, item.node.matches('.project') ? item.node.textContent : '']
        .join(' ').toLowerCase();
    }
    let active = 0;
    function mark(i) {
      const n = results.children.length;
      if (!n || !results.firstElementChild.matches('a')) return;
      active = (i + n) % n;
      for (const a of results.children) {
        const selected = a === results.children[active];
        a.classList.toggle('active', selected);
        a.setAttribute('aria-current', selected);
      }
      const current = results.children[active];
      box.setAttribute('aria-activedescendant', current.id);
      if (find.open) current.scrollIntoView({block:'nearest'});
    }
    function search() {
      const q = box.value.trim().toLowerCase();
      results.replaceChildren();
      box.removeAttribute('aria-activedescendant');
      const found = q ? index.filter(x => x.text.includes(q)) : index.filter(x => x.kind === '区块');
      $('#result-count').textContent = '找到 ' + found.length + ' 条结果';
      for (const item of found) {
        const a = document.createElement('a');
        a.href = '#' + (item.node.id || item.s);
        a.id = 'hit-' + results.childElementCount;
        const kind = document.createElement('small');
        kind.textContent = item.kind;
        a.append(item.label, kind);
        a.onclick = e => { e.preventDefault(); find.close(); jump(item.node); };
        results.append(a);
      }
      if (!found.length) {
        const p = document.createElement('p');
        p.textContent = '没有匹配的内容，换个关键词试试。';
        results.append(p);
      }
      mark(0);
    }
    function open() {
      drawer.close();
      box.value = '';
      search();
      find.showModal();
      box.focus();
    }
    $('#search-open').onclick = open;
    box.oninput = search;
    box.onkeydown = e => {
      if (e.isComposing) return;
      if (e.key === 'Escape') {
        e.preventDefault();
        find.close();
        return;
      }
      if (e.key === 'ArrowDown' || e.key === 'ArrowUp') {
        e.preventDefault(); mark(active + (e.key === 'ArrowDown' ? 1 : -1));
      }
      // 避免回车的默认动作再次触发新弹窗中刚获得焦点的关闭按钮。
      if (e.key === 'Enter') {
        e.preventDefault();
        $('.active', results)?.click();
      }
    };
    document.addEventListener('keydown', e => {
      if (e.key !== '/' || e.ctrlKey || e.metaKey || e.altKey || e.isComposing ||
          $('dialog[open]') || e.target.matches('input,textarea') || root.classList.contains('gate-on')) return;
      e.preventDefault(); open();
    });
  }

  // 工作台只读取当前页的内容，Markdown 更新后不需要再维护一份数据。
  function initDesk() {
    const files = $('.files', desk), folders = all('.folders a', desk);
    function folder(link) {
      const id = link.hash.slice(1);
      const section = byId(id);
      for (const a of folders) a.removeAttribute('aria-current');
      link.setAttribute('aria-current','page');
      $('.window-head', desk).textContent = '~/' + id;
      files.replaceChildren();
      function entry(el, name, note) {
        const a = document.createElement('a');
        a.href = '#' + (el.id || id);
        const label = document.createElement('b'), desc = document.createElement('small');
        label.textContent = name; desc.textContent = note;
        a.append(label,desc);
        a.onclick = e => {
          e.preventDefault();
          if (el.matches('.project')) showProject(el);
          else { desk.close(); jump(el); }
        };
        files.append(a);
      }
      if (id === 'projects') {
        for (const row of projects) entry(row, row.dataset.k, $('.desc', row).textContent);
      } else if (id === 'about') {
        const prose = $('.prose', section).cloneNode(true);
        all('[data-k]', prose).forEach(el => el.removeAttribute('data-k'));
        files.append(prose);
      } else if (id === 'skills' || id === 'interests') {
        for (const group of all('.skill-group',section)) {
          entry(group, group.dataset.k, all('[data-k]', group).map(x => x.dataset.k).join(' · '));
        }
      } else if (id === 'timeline') {
        for (const li of all('li',section)) entry(li, $('.t-body h4', li).textContent, $('.t-when', li).textContent);
      } else entry(section, '核心面板', '查看芯片与站点信息');
    }
    folders.forEach(link => {
      const svg = document.createElementNS('http://www.w3.org/2000/svg','svg');
      const use = document.createElementNS(svg.namespaceURI,'use');
      use.setAttribute('href','#folder');
      svg.setAttribute('aria-hidden','true');
      svg.append(use); link.prepend(svg);
      link.onclick = e => { e.preventDefault(); folder(link); };
    });
    all('[data-desk]').forEach(button => button.onclick = () => {
      if (!files.childElementCount) {
        folder(folders[0]);
        window.FX?.sky($('.sky canvas', desk));
      }
      desk.showModal();
    });
    const launch = $('#launch-battle');
    launch.onclick = () => {
      if (window.playHarbour) { window.playHarbour(); return; }
      const script = document.createElement('script');
      const caption = $('span', launch);
      launch.disabled = true;
      caption.textContent = '正在载入…';
      script.src = 'battle.js';
      script.onload = script.onerror = () => {
        launch.disabled = false;
        caption.textContent = window.playHarbour ? '港湾夜战' : '载入失败，重试';
        if (desk.open && window.playHarbour) window.playHarbour();
        script.remove();
      };
      document.head.append(script);
    };
  }

  function boot(target) {
    if (!byId('about').querySelector('.prose').childElementCount) byId('about').hidden = true;
    for (const section of all('.content>section')) {
      if (!section.querySelector('.skill-group, .timeline, .project, .prose, #core-board')) section.hidden = true;
    }
    if (!projects.length) all('.cta .primary,.skip').forEach(link => link.hidden = true);
    root.classList.add('ready');
    all('dialog').forEach(d => {
      $('[data-close]', d).onclick = () => d.close();
      d.addEventListener('click', e => {
        if (e.target !== d) return;
        const r = d.getBoundingClientRect();
        if (e.clientX >= r.left && e.clientX <= r.right && e.clientY >= r.top && e.clientY <= r.bottom) return;
        // 点遮罩与按 Escape 一致，战斗进行中先暂停，避免误触丢掉本局。
        if (d.requestClose) d.requestClose();
        else if (d.dispatchEvent(new Event('cancel', {cancelable:true}))) d.close();
      });
    });
    initNav();
    initClock();
    initCatalog();
    initSearch();
    initDesk();
    const board = $('#core-board');
    window.FX?.chip.start($('#chip-canvas'), {reduced, label:board.dataset.label, sub:board.dataset.sub});
    if (target?.startsWith('#')) jump(byId(target.slice(1)));
  }

  paintMascot();
  if (!initGate(target => withWelcome(() => boot(target)))) withWelcome(() => boot(null));
})();
)JS");
}
}  // namespace ssg
