// 仅在活动期间加载。生成的独立脚本包含开场插画、样式和烟花。
#include "assets.hpp"
#include "new_year_fireworks.hpp"
#include "new_year_gift.hpp"
#include "new_year_harbour.hpp"
#include "new_year_lanterns.hpp"

namespace ssg {
std::string newYearJs() {
    return std::string(R"NY(/* 由 src/web_new_year.cpp 和 src/new_year_*.hpp 生成 */
(() => {
  'use strict';
  const end = Number(document.currentScript.dataset.end);
  const styles = `
/* 整个活动界面只在有效期内装载。 */
#ny-intro {
  --cream:#fff1c9; --golden:#ffcf79;
  position:fixed; inset:0; width:100%; height:100%; height:100dvh; max-width:none; max-height:none;
  border:0; margin:0; padding:0; border-radius:0; overflow:hidden; background:#101531;
  color:var(--cream); text-align:center; isolation:isolate; animation:none;
}
#ny-intro::backdrop {background:#101531;backdrop-filter:none}
#ny-harbour,#ny-fireworks {position:fixed;inset:0;width:100%;height:100%;pointer-events:none}
#ny-harbour {z-index:-3}
#ny-fireworks {z-index:35}
#ny-intro #ny-fireworks {z-index:-1}
#ny-intro svg,#ny-launch svg {fill:initial;stroke:none;pointer-events:none;height:auto}
#ny-intro .ny-trim {
  width:min(34vw,58dvh,610px); position:absolute;top:0;left:0;z-index:-2;
  transition:opacity .65s,translate .65s;
}
#ny-intro .ny-right {left:auto;right:0;transform:scaleX(-1)}
.ny-swing {animation:ny-sway 4.3s ease-in-out infinite alternate}
.ny-slow {animation-delay:-3s;animation-duration:3.1s}
@keyframes ny-sway {from {transform:rotate(-5deg)} to {transform:rotate(6deg)}}
#ny-intro .ny-skip {
  position:absolute;right:max(20px,env(safe-area-inset-right));top:max(16px,env(safe-area-inset-top));
  color:#fff2d9; font-size:.9rem; border-radius:28px; gap:.55em; padding:0 17px;z-index:2;
  background:#151735a8; border:1px solid #ffebb845; backdrop-filter:blur(10px);
}
.ny-skip::after {content:"";width:.45em;height:.45em;border-right:1.5px solid;border-top:1.5px solid;transform:rotate(45deg)}
#ny-intro .ny-skip:hover {background:#553444}
.ny-blessing {position:absolute;inset:10.5% 0 auto;pointer-events:none;animation:ny-arrive .78s ease-out both}
.ny-date {
  font:normal min(4.7dvh,8vw,48px)/1 Georgia,"Times New Roman",serif;
  font-variant-numeric:lining-nums;color:var(--golden);letter-spacing:.21em;display:flex;
  align-items:center;justify-content:center;text-indent:.21em;gap:.58em;text-shadow:0 1px 20px #ffbc5e7a;
}
.ny-date::before,.ny-date::after {
  content:""; width:2.2em;height:.33em;background:linear-gradient(90deg,#fcb85300,#ffdc91);
  clip-path:polygon(0 46%,82% 43%,92% 0,100% 50%,92% 100%,82% 57%,0 54%);
}
.ny-date::after {transform:scaleX(-1)}
#ny-title {
  margin:1.4dvh 0; font:900 min(10.2dvh,14vw,118px)/1.21 "STKaiti","KaiTi","Songti SC",SimSun,serif;
  letter-spacing:.12em; text-indent:.12em; color:#fff2be;
  background:linear-gradient(#fffce4 18%,#ffe1a5 66%,#ffc178);
  -webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent;
  filter:drop-shadow(0 3px #943925) drop-shadow(0 0 23px #ffac4842);
}
#ny-wish {
  font-size:clamp(14px,min(2.5dvh,4vw),23px);line-height:1.55;letter-spacing:.16em;
  text-indent:.16em;color:#fff0df;text-shadow:0 1px 5px #120e29;
}
#ny-present {
  position:absolute;top:39%;left:50%;transform:translateX(-50%);
  display:block;width:min(46dvh,83vw,530px);height:46%;
  isolation:isolate;outline:none;touch-action:manipulation;-webkit-tap-highlight-color:transparent;
}
#ny-present::before {
  content:"";position:absolute;inset:-6% -18% 8%;z-index:-1;
  background:radial-gradient(ellipse,#ffeb9566 0%,#ffad5645 30%,#ffb15200 68%);
  animation:ny-breathe 2.4s ease-in-out infinite alternate;
}
#ny-intro #ny-gift {
  position:absolute;left:0;top:39%;width:100%;transform:translateY(-50%);overflow:visible;
  filter:drop-shadow(0 12px 12px #230e3461);
}
.ny-box {transform-origin:200px 295px;animation:ny-drop .83s cubic-bezier(.2,.7,.3,1) both}
.ny-lid {transform-origin:200px 130px;animation:ny-wiggle 3.3s ease-in-out 1.05s infinite}
.ny-sparks {animation:ny-breathe 1.7s ease-in-out infinite alternate;transform-origin:center}
.ny-paws,.ny-kitten,.ny-beam {opacity:0;transform-origin:200px 130px}
#ny-present:hover .ny-lid {animation:ny-lift .5s ease-in-out infinite alternate}
.ny-call {
  position:absolute;bottom:0;left:50%;display:flex;align-items:center;justify-content:center;
  gap:.8em; white-space:nowrap; height:clamp(46px,6.5dvh,66px);padding:0 2em;
  background:linear-gradient(#ffefb9,#ffc567);color:#672522;
  border:1px solid #fff4c3;box-shadow:0 3px 0 #bc602d,0 6px 25px #1a11389e,inset 0 0 0 3px #fff5c663;
  border-radius:80px;font-size:clamp(16px,2.14dvh,21px);letter-spacing:.12em;font-weight:700;
  transform:translateX(-50%);transition:translate .2s,filter .2s;
}
.ny-call::before,.ny-call::after {content:"";height:.45em;width:.45em;transform:rotate(45deg);background:#b36230}
#ny-present:hover .ny-call {translate:0 -2px;filter:brightness(1.07)}
#ny-present:active .ny-call {translate:0 2px}
#ny-present:focus-visible .ny-call,#ny-intro .ny-skip:focus-visible,#ny-launch:focus-visible {outline:2px solid #fff0be;outline-offset:5px}
#ny-present[autofocus]:focus-visible .ny-call {outline-color:#ffda8775;box-shadow:0 3px #bd5e2c,0 1px 32px #ffb14457}
@keyframes ny-arrive {from {opacity:0;transform:translateY(14px)}}
@keyframes ny-breathe {from {opacity:.54;scale:.94}to {opacity:1;scale:1.04}}
@keyframes ny-drop {
  0% {opacity:0;transform:translateY(-84px) scale(.86)}
  55% {opacity:1;transform:scale(1.06,.93)}
  76% {transform:translateY(-9px) scale(.98,1.03)}
  100% {transform:none}
}
@keyframes ny-wiggle {
  0%,29%,100% {transform:none}
  6%,17% {transform:translateY(-6px) rotate(-3deg)}
  12%,22% {transform:translateY(-3px) rotate(3deg)}
}
@keyframes ny-lift {to {transform:translateY(-9px) rotate(-3deg)}}
#ny-intro.ny-open .ny-trim {opacity:0;translate:0 -25%}
#ny-intro.ny-open .ny-lid {animation:ny-unbox .91s ease-in both;opacity:0}
#ny-intro.ny-open .ny-beam {animation:ny-light .85s both}
#ny-intro.ny-open .ny-seam {opacity:0}
#ny-intro.ny-open .ny-kitten {opacity:1;animation:ny-pop .65s .24s both}
#ny-intro.ny-open .ny-paws {opacity:1;animation:ny-pop .42s .53s both}
#ny-intro.ny-open #ny-wish {animation:ny-arrive .6s both}
#ny-intro.ny-open .ny-box {animation:none}
@keyframes ny-unbox {
  0% {opacity:1;transform:none}
  18% {opacity:1;transform:translateY(3px) scale(1.05,.89)}
  48% {opacity:1;transform:translate(65px,-130px) rotate(21deg)}
  100% {opacity:0;transform:translate(244px,-152px) rotate(85deg) scale(.4)}
}
@keyframes ny-pop {
  0% {opacity:0;transform:translateY(18px) scale(.1)}
  68% {opacity:1;transform:translateY(-6px) scale(1.09)}
  100% {opacity:1;transform:none}
}
@keyframes ny-light {0%,100% {opacity:0}38% {opacity:.92}}
#ny-intro.ny-exit {opacity:0;transition:opacity .48s ease;pointer-events:none}
#ny-intro.ny-exit::backdrop {background:transparent;transition:background .48s}
#ny-launch {
  position:fixed;z-index:31;right:max(16px,env(safe-area-inset-right));bottom:max(18px,env(safe-area-inset-bottom));
  min-height:46px;border-radius:32px;padding:0 16px 0 12px;color:#ffefbe;
  font-weight:600;font-size:.94rem;letter-spacing:.04em;gap:7px;
  border:1px solid #ffcc83;background:linear-gradient(130deg,#af2135,#891d36);
  box-shadow:inset 0 0 0 3px #ffda8217,0 5px 18px #4d122d42;
}
#ny-launch svg {width:25px;stroke:#ffdf87;fill:none;stroke-width:1.7}
#ny-launch:hover {transform:translateY(-2px);filter:brightness(1.15)}
#ny-launch:active {transform:scale(.95)}
body:has(#back-top:not([hidden])) #ny-launch {right:76px}
body:has(dialog[open]) #ny-launch {display:none}
/* 活动结束时这份样式会一起移除。 */
footer.wrap {padding-bottom:max(78px,calc(60px + env(safe-area-inset-bottom)))}
@media (max-height:510px) and (min-width:480px) {
  .hero .cat {left:0;right:auto}
}
@media(max-aspect-ratio:4/5) {
  #ny-intro .ny-trim {width:min(50vw,29dvh);top:0}
  #ny-intro .ny-skip {top:auto;bottom:max(2dvh,env(safe-area-inset-bottom));right:50%;transform:translateX(50%);background:none;border:0;backdrop-filter:none}
  .ny-blessing {top:clamp(10.5dvh,27dvh - 21vw,18dvh)}
  #ny-present {top:39%;height:44%;width:min(44dvh,82vw)}
}
@media(max-height:540px) {
  #ny-intro .ny-skip {top:6px;bottom:auto;right:10px;transform:none;font-size:.8rem;min-height:38px}
  .ny-blessing {top:5%}
  #ny-title {font-size:min(10dvh,12vw);margin:.7dvh 0}
  #ny-wish {letter-spacing:.06em}
  #ny-present {top:36%;height:58%;width:min(45dvh,77vw)}
  .ny-call {height:42px;font-size:14px;padding:0 1.5em}
}
@media(prefers-reduced-motion:reduce) {
  #ny-intro *,#ny-intro,#ny-intro::backdrop,#ny-launch {animation:none!important;transition:none!important}
}
@media print {#ny-intro,#ny-launch,#ny-fireworks {display:none!important}}
`;
  const gift = `)NY") + kGift + R"NY(`;
  const lanterns = `)NY" + kLanterns + R"NY(`;
)NY" + kHarbour + kFireworks + R"NY(
  function mount() {
    const root = document.documentElement;
    const isHome = root.classList.contains('ny-wait') &&
      (!location.hash || location.hash === '#top') && !document.querySelector('dialog[open]');
    root.classList.remove('ny-wait');
    if (!(Date.now() < end)) return;

    const reduced = matchMedia('(prefers-reduced-motion: reduce)').matches;
    const css = document.createElement('style');
    css.textContent = styles;
    document.head.append(css);

    const launch = document.createElement('button');
    launch.id = 'ny-launch';
    launch.innerHTML = `
      <svg viewBox="0 0 32 32" aria-hidden="true">
        <path d="M15 2v6m-8-3 4 5m-9 3 7 1m-4 8 5-4m13-13-4 5m9 3-7 1m4 8-5-4M15 20q0 5-4 9"/>
        <path d="m15 11 1 3 3 1-3 1-1 3-1-3-3-1 3-1Z" fill="#fff4ba" stroke="none"/>
        <path d="M24 24v5m-2.5-2.5h5M4 4h.1M29 6h.1" stroke="#fff4ba"/>
      </svg>放烟花`;
    const canvas = document.createElement('canvas');
    canvas.id = 'ny-fireworks';
    canvas.setAttribute('aria-hidden','true');
    document.body.append(launch,canvas);
    const show = createFireworks(canvas, reduced);
    let intro, redraw, expiry, exitTimer, transitionTimer, openTime;
    function closeIntro() {
      if (!intro) return;
      clearTimeout(exitTimer);
      clearTimeout(transitionTimer);
      cancelAnimationFrame(redraw);
      window.removeEventListener('resize', resizeHarbour);
      window.removeEventListener('hashchange', closeIntro);
      intro.close();
      document.body.append(canvas);
      intro.remove();
      intro = null;
    }
    function resizeHarbour() {
      cancelAnimationFrame(redraw);
      redraw = requestAnimationFrame(() => drawNewYearHarbour(intro.querySelector('#ny-harbour')));
    }
    // 后台标签页的计时器可能被浏览器延迟，重新显示和点击时再核对一次。
    function expired() {
      if (Date.now() < end) return false;
      clearTimeout(expiry);
      document.removeEventListener('visibilitychange', checkTime);
      window.removeEventListener('pageshow', checkTime);
      window.removeEventListener('focus', checkTime);
      closeIntro();
      show.stop();
      canvas.remove();
      launch.remove();
      css.remove();
      return true;
    }
    function checkTime() {
      clearTimeout(expiry);
      if (!expired()) expiry = setTimeout(checkTime, end - Date.now());
    }
    document.addEventListener('visibilitychange', checkTime);
    window.addEventListener('pageshow', checkTime);
    window.addEventListener('focus', checkTime);
    checkTime();
    launch.onclick = () => {
      if (!expired()) show.play(false);
    };
    if (!isHome || !launch.isConnected || !window.HTMLDialogElement) return;
    intro = document.createElement('dialog');
    intro.id = 'ny-intro';
    intro.setAttribute('aria-labelledby','ny-title');
    intro.setAttribute('aria-describedby','ny-wish');
    intro.innerHTML = `
      <canvas id="ny-harbour" aria-hidden="true"></canvas>
      ${lanterns}
      <div class="ny-blessing">
        <div class="ny-date">2027</div>
        <h2 id="ny-title">元旦快乐</h2>
        <p id="ny-wish" aria-live="polite">莫璃给你准备了一份新年礼物</p>
      </div>
      <button id="ny-present" autofocus>
        ${gift}
        <span class="ny-call">拆开礼盒</span>
      </button>
      <button class="ny-skip">跳过</button>`;
    intro.append(canvas);
    document.body.append(intro);
    const present = intro.querySelector('#ny-present');
    present.onblur = () => present.removeAttribute('autofocus');
    const skip = intro.querySelector('.ny-skip');
    const leave = () => {
      show.stop();
      closeIntro();
    };
    skip.onclick = leave;
    intro.oncancel = e => { e.preventDefault(); leave(); };
    present.onclick = () => {
      if (expired()) return;
      if (intro.classList.contains('ny-open')) {
        if (performance.now()-openTime > 450) leave();
        return;
      }
      openTime = performance.now();
      intro.classList.add('ny-open');
      intro.querySelector('#ny-wish').textContent = '愿新的一年，你的梦想都闪闪发光';
      present.querySelector('.ny-call').textContent = '进入主页';
      skip.hidden = true;
      exitTimer = setTimeout(() => {
        intro.classList.add('ny-exit');
        transitionTimer = setTimeout(closeIntro, reduced ? 0 : 480);
      }, reduced ? 2400 : 3950);
      show.play(true);
    };
    window.addEventListener('resize', resizeHarbour);
    window.addEventListener('hashchange', closeIntro);
    intro.showModal();
    drawNewYearHarbour(intro.querySelector('#ny-harbour'));
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', mount, {once:true});
  } else {
    mount();
  }
})();
)NY";
}
}  // namespace ssg
