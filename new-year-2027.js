/* 由 src/web_new_year.cpp 和 src/new_year_*.hpp 生成 */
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
  const gift = `
<svg id="ny-gift" viewBox="0 0 400 334" aria-hidden="true">
  <defs>
    <linearGradient id="ny-red">
      <stop stop-color="#a01b32"/><stop offset=".04" stop-color="#e93635"/>
      <stop offset=".34" stop-color="#ff5040"/><stop offset=".75" stop-color="#de2c31"/>
      <stop offset=".97" stop-color="#af1329"/><stop offset="1" stop-color="#81122b"/>
    </linearGradient>
    <linearGradient id="ny-satin" x2=".2" y2="1">
      <stop stop-color="#ff9162"/><stop offset=".2" stop-color="#ff5c3c"/>
      <stop offset=".75" stop-color="#df2333"/><stop offset="1" stop-color="#a41131"/>
    </linearGradient>
    <linearGradient id="ny-band">
      <stop stop-color="#ba5720"/><stop offset=".07" stop-color="#ffb738"/><stop offset=".23" stop-color="#fff0a4"/>
      <stop offset=".55" stop-color="#ffcb55"/><stop offset=".86" stop-color="#ed8825"/><stop offset=".96" stop-color="#ffce67"/><stop offset="1" stop-color="#c46618"/>
    </linearGradient>
    <linearGradient id="ny-gold" x1=".1" y1="0" x2=".8" y2="1">
      <stop stop-color="#ffb43d"/><stop offset=".21" stop-color="#fff5aa"/>
      <stop offset=".47" stop-color="#ffcd51"/><stop offset=".8" stop-color="#ed8121"/><stop offset="1" stop-color="#ffdb75"/>
    </linearGradient>
    <linearGradient id="ny-fold" x1=".3" y1="0" x2=".62" y2="1">
      <stop stop-color="#a13d1e"/><stop offset=".54" stop-color="#db731c"/><stop offset="1" stop-color="#ffe279"/>
    </linearGradient>
    <linearGradient id="ny-flare" x2="0" y2="1">
      <stop stop-color="#fff7b3" stop-opacity="0"/><stop offset="1" stop-color="#fff3a8"/>
    </linearGradient>
    <radialGradient id="ny-shade">
      <stop stop-color="#190c26" stop-opacity=".9"/><stop offset=".7" stop-color="#230f2c" stop-opacity=".5"/>
      <stop offset="1" stop-color="#240e2f" stop-opacity="0"/>
    </radialGradient>
    <path id="ny-glint" d="M0-13Q2-2 10 0Q2 2 0 13Q-2 2-10 0Q-2-2 0-13" fill="#ffedac"/>
    <g id="ny-loop">
      <path d="M198 90C143 83 99 84 84 67C74 53 84 23 101 15C123 3 159 26 198 68Z"
        fill="url(#ny-gold)" stroke="#ffd169" stroke-width="2"/>
      <path d="M84 63C83 44 108 32 135 44C157 52 180 75 195 83C155 95 85 86 84 63" fill="url(#ny-fold)"/>
      <path d="M85 64Q99 31 151 54Q114 30 93 45Q84 50 85 64" fill="#fff1a0"/>
      <path d="M91 67Q110 82 152 78L193 83Q127 93 98 77Z" fill="#ffcd57"/>
      <path d="M100 20C120 4 158 35 181 59C144 27 120 19 100 20" fill="#fff8ce"/>
      <path d="M160 48L195 75L191 65Z" fill="#da6c23"/>
    </g>
    <g id="ny-tail">
      <path d="M188 79C144 69 113 90 101 121L82 153L118 147L135 175Q142 119 191 94Z" fill="#671125" opacity=".36"/>
      <path d="M193 79C139 63 117 91 99 122L78 146L115 141L132 166Q143 113 194 94Z" fill="url(#ny-gold)" stroke="#ffce5b" stroke-width="1.5"/>
      <path d="M85 141Q103 126 117 103Q137 75 177 81C128 85 124 123 85 141" fill="#fff5a7"/>
      <path d="M132 163C136 127 155 98 190 90Q145 115 132 163" fill="#bd5216"/>
    </g>
    <g id="ny-panel">
      <path d="M93 165V266Q108 266 108 281H165M102 170V257Q118 260 118 273H162" fill="none" stroke="#ffcb71" stroke-width="1.5" opacity=".8"/>
      <use href="#ny-glint" transform="translate(130 218) scale(1.2)"/>
      <use href="#ny-glint" transform="translate(149 194) scale(.48)"/>
      <use href="#ny-glint" transform="translate(150 246) scale(.45)"/>
      <path d="M115 185v2m-4 52v2m22 16v2m21-39v2" stroke="#ffdb84" stroke-linecap="round" stroke-width="3"/>
    </g>
    <g id="ny-paw">
      <path d="M-18 3C-18-21 18-21 18 3C18 21-18 21-18 3" fill="#fff0ce" stroke="#783338" stroke-width="3"/>
      <path d="M-7 6v7M6 6v7" stroke="#da8e6a" stroke-linecap="round" stroke-width="3"/>
    </g>
  </defs>
  <ellipse cx="200" cy="298" rx="175" ry="27" fill="url(#ny-shade)"/>
  <g class="ny-box">
    <path d="M76 122L90 91H310L324 122V155H76Z" fill="#892034" stroke="#ffb652" stroke-width="4"/>
    <path d="M77 135L33 10H367L323 135Z" fill="url(#ny-flare)" class="ny-beam"/>
    <g class="ny-kitten" stroke="#713635" stroke-width="3.8" stroke-linejoin="round">
      <path d="M132 121Q118 104 127 78L124 34Q126 25 135 29L169 48Q198 38 229 48L265 29Q276 25 276 36L273 79Q283 108 263 124L247 164H151Z" fill="#ffbd6a"/>
      <path d="M137 70L134 42L160 57M264 70L266 42L240 57" fill="#f78373" stroke="none"/>
      <path d="M132 101Q144 119 172 113C194 112 175 85 201 84C220 84 211 109 227 112Q259 117 270 95Q270 144 199 144Q135 138 132 101Z" fill="#fff0cd" stroke="none"/>
      <path d="M181 48l5 12m14-14v15m18-13-4 12" stroke="#ec8046" stroke-width="7" stroke-linecap="round"/>
      <path d="M150 89q10-15 21 0m58 0q11-15 21 0m-64 8q8 14 14 0q7 14 14 0" stroke="#4a2433" stroke-width="5" fill="none" stroke-linecap="round"/>
      <path d="M195 91h10l-5 6Z" fill="#5d2733" stroke-width="2.5"/>
      <path d="M145 101h13m85 0h13" stroke="#fb866e" stroke-width="9" stroke-linecap="round"/>
      <path d="M118 88l16 5m-17 14 16-3m147-16-15 5m16 14-16-3" stroke-linecap="round"/>
      <path d="M248 40l4 9 10 2-7 7 1 10-9-5-9 4 2-10-7-7 10-1Z" fill="#ffe77b" stroke-width="2.5"/>
    </g>
    <path d="M76 127H324V281Q324 294 312 295Q200 301 88 295Q76 294 76 281Z" fill="url(#ny-red)" stroke="#8b1b2b" stroke-width="3"/>
    <path d="M80 142V279Q80 289 91 291M322 273Q322 291 311 291L232 295" stroke="#ffad6f" stroke-width="3" fill="none"/>
    <use href="#ny-panel"/><use href="#ny-panel" transform="translate(400 0) scale(-1 1)"/>
    <path d="M170 130H230V298H170Z" fill="url(#ny-band)"/>
    <path d="M177 130V294M223 130V294" stroke="#fff4ad" stroke-width="2" opacity=".77"/>
    <path d="M77 129H323V169L77 160Z" fill="#780e21" opacity=".36" class="ny-seam"/>
    <path d="M77 129H323" stroke="#ffe383" stroke-width="6"/>
    <g transform="translate(200 220)">
      <circle r="28" fill="#a24629" cy="3"/>
      <circle r="27" fill="url(#ny-gold)" stroke="#fff3a9" stroke-width="2"/>
      <circle r="21" fill="#b72234" stroke="#bf571f" stroke-width="2"/>
      <path d="M0 13L-13 0C-18-10-5-14 0-7C5-14 18-10 13 0Z" fill="url(#ny-gold)"/>
    </g>
    <g class="ny-paws"><use href="#ny-paw" x="141" y="135"/><use href="#ny-paw" x="259" y="135"/></g>
    <g class="ny-lid">
      <path d="M64 104L80 83Q83 79 90 79H310Q317 79 320 83L336 104Z" fill="#ff8556" stroke="#ffae69" stroke-width="3"/>
      <rect x="62" y="100" width="276" height="54" rx="8" fill="url(#ny-satin)" stroke="#a22430" stroke-width="2.5"/>
      <path d="M66 109Q66 104 73 104H328M65 145H335" stroke="#ffdc7e" stroke-width="3" fill="none"/>
      <path d="M167 100H233V154H167Z" fill="url(#ny-band)"/>
      <path d="M174 102V152M226 102V152" stroke="#ffefa3" stroke-width="2"/>
      <use href="#ny-tail"/><use href="#ny-tail" transform="translate(400 0) scale(-1 1)"/>
      <use href="#ny-loop"/><use href="#ny-loop" transform="translate(400 0) scale(-1 1)"/>
      <rect x="176" y="63" width="48" height="45" rx="15" fill="url(#ny-gold)" stroke="#df7621" stroke-width="2"/>
      <path d="M184 82Q185 68 204 70" fill="none" stroke="#fff4b2" stroke-width="4" stroke-linecap="round"/>
      <use href="#ny-glint" transform="translate(111 21) scale(.88)"/>
    </g>
  </g>
  <g class="ny-sparks">
    <use href="#ny-glint" x="43" y="85"/>
    <use href="#ny-glint" x="364" y="179"/>
    <use href="#ny-glint" transform="translate(57 246) scale(.63)"/>
    <use href="#ny-glint" transform="translate(338 51) scale(.77)"/>
  </g>
</svg>
`;
  const lanterns = `
<svg class="ny-trim" viewBox="0 0 440 300" aria-hidden="true">
  <defs>
    <radialGradient id="ny-lamp" cx=".5" cy=".56" r=".56">
      <stop stop-color="#ffbc57"/><stop offset=".48" stop-color="#ff5f30"/>
      <stop offset=".89" stop-color="#cc182b"/><stop offset="1" stop-color="#8e1430"/>
    </radialGradient>
    <radialGradient id="ny-halo">
      <stop stop-color="#ff902e" stop-opacity=".38"/><stop offset="1" stop-color="#ff5b25" stop-opacity="0"/>
    </radialGradient>
    <g id="ny-lantern">
      <circle cy="53" r="103" fill="url(#ny-halo)"/>
      <g fill="none" stroke="#eca345" stroke-width="2">
        <path d="M0 0V18M0 94V116M0 116l-5 6 5 7 5-7Z"/>
        <ellipse cy="54" rx="44" ry="39" fill="url(#ny-lamp)"/>
        <ellipse cy="54" rx="30" ry="39" opacity=".65"/>
        <ellipse cy="54" rx="11" ry="39" opacity=".6"/>
        <path d="M-32 28Q0 34 32 28M-32 80Q0 74 32 80"/>
      </g>
      <path d="M-17 13H17L19 22H-19ZM-19 86H19L17 94H-17Z" fill="#f9b044" stroke="#a7452b" stroke-width="1.5"/>
      <path d="M-13 17H12M-13 90H12" stroke="#ffe996" stroke-width="3"/>
      <path d="M0 37Q2 51 13 54Q2 57 0 71Q-2 57-13 54Q-2 51 0 37" fill="#fff1a8"/>
      <circle cy="104" r="4" fill="#f35131"/><circle cy="132" r="4" fill="#ffbe51"/>
      <path d="M-3 136H3L6 164L0 161L-6 164Z" fill="#e74031"/>
      <path d="M0 137V161M-4 138H4" stroke="#ffbf58" stroke-width="1.7"/>
    </g>
    <g id="ny-bulb">
      <circle r="19" fill="url(#ny-halo)"/><circle r="3" fill="#ffe494"/>
    </g>
    <g id="ny-string">
      <path d="M-2 20Q189 137 398-12M-4 76Q120 145 306-13" fill="none" stroke="#c9804f" stroke-width="1.5"/>
      <use href="#ny-bulb" x="19" y="32"/><use href="#ny-bulb" x="69" y="55"/>
      <use href="#ny-bulb" x="123" y="68"/><use href="#ny-bulb" x="181" y="70"/>
      <use href="#ny-bulb" x="232" y="65"/><use href="#ny-bulb" x="275" y="52"/>
      <use href="#ny-bulb" x="312" y="37"/><use href="#ny-bulb" x="353" y="16"/>
      <use href="#ny-bulb" x="40" y="93"/><use href="#ny-bulb" x="154" y="79"/>
      <g transform="translate(98 94)"><use class="ny-swing" href="#ny-lantern"/></g>
      <g transform="translate(215 64) scale(.66)"><use class="ny-swing ny-slow" href="#ny-lantern"/></g>
    </g>
  </defs>
  <use href="#ny-string"/>
</svg>
<svg class="ny-trim ny-right" viewBox="0 0 440 300" aria-hidden="true"><use href="#ny-string"/></svg>
`;

// 元旦夜港。固定种子保证礼盒打开前后是同一片星空，按画面高度布局。
function drawNewYearHarbour(canvas) {
  const box = canvas.getBoundingClientRect();
  if (!box.width || !box.height) return;
  const dpr = Math.min(2, window.devicePixelRatio || 1);
  canvas.width = Math.round(box.width * dpr);
  canvas.height = Math.round(box.height * dpr);
  const c = canvas.getContext('2d');
  const w = 800 * canvas.width / canvas.height, sea = 600;
  const scale = Math.max(.52, Math.min(1.08, w / 1150));
  c.scale(canvas.height / 800, canvas.height / 800);
  let seed = 20270101;
  const rand = () => (seed = seed * 16807 % 2147483647) / 2147483647;
  function gradient(g, stops) {
    for (const [u, color] of stops) g.addColorStop(u, color);
    return g;
  }
  function rect(x,y,a,b,color) {
    c.fillStyle = color; c.fillRect(x,y,a,b);
  }
  function path(color, points, stroke = 0) {
    c.beginPath();
    for (const [x,y] of points) c.lineTo(x,y);
    if (stroke) { c.lineWidth = stroke; c.strokeStyle = color; c.stroke(); }
    else { c.fillStyle = color; c.fill(); }
  }
  function light(x,y,r,color) {
    rect(x-r,y-r,r*2,r*2,gradient(c.createRadialGradient(x,y,0,x,y,r),
      [[0,color],[1,color.slice(0,7)+'00']]));
  }

  rect(0,0,w,sea,gradient(c.createLinearGradient(0,0,0,sea),[
    [0,'#090f2a'],[.35,'#171e49'],[.61,'#373568'],[.8,'#795889'],
    [.91,'#d18391'],[.97,'#ffaf89'],[1,'#ffda9a']]));
  for (let i=0; i<w*.19; i++) {
    const x=rand()*w, y=rand()*485, size=.35+rand()*1.35;
    c.beginPath(); c.arc(x,y,size*.56,0,Math.PI*2);
    c.fillStyle = ['#c5d7ff75','#fff0d0c2','#cddbffc2'][i%3]; c.fill();
    if (i%17===0) {
      light(x,y,10,'#ffdda039');
      path('#fff2d2',[[x-3,y],[x-.6,y-.6],[x,y-4],[x+.6,y-.6],
                      [x+3,y],[x+.6,y+.6],[x,y+4],[x-.6,y+.6]]);
    }
  }
  for (let i=0; i<42; i++) {
    const x=rand()*w, y=352+rand()*209, a=(30+rand()*170)*scale;
    if (Math.abs(x/w-.5)<.21) continue;
    path(y<456?'#958ad51a':'#ffb19337',[[x-a,y],[x-a*.3,y-2],[x,y-5],
      [x+a*.16,y-5],[x+a*.32,y-3],[x+a,y-1],[x+a*.23,y+1]]);
  }
  // 山脊向港口中央退去，远处留一线天光。
  for (let j=0; j<3; j++) {
    const ridge=[[0,sea]];
    for(let x=0; x<w+19; x+=18) {
      const a=Math.abs(2*x/w-1);
      const height=15+65*a + (14*Math.sin(x/79+j*4)+9*Math.sin(x/31-j*6)+rand()*8)*(.4+a);
      ridge.push([x,sea-height*(1-j*.26)+j*6]);
    }
    ridge.push([w,sea]);
    path(['#8655829c','#544575bb','#34345f'][j],ridge);
  }
  rect(0,sea,w,200,gradient(c.createLinearGradient(0,sea,0,800),[
    [0,'#cb7a87'],[.08,'#835782'],[.27,'#493e70'],[.66,'#20274e'],[1,'#0e1635']]));
  function shimmer(x,y,depth,width,color) {
    for(let i=0; i<depth/2; i++) {
      const k=rand(), a=width*(.18+k);
      rect(x-a*rand(),y+depth*k*k,a*(.15+rand()*.68),.5+rand()*1.5,color);
    }
  }
  for(let i=0; i<w*1.6; i++) {
    const v=rand();
    rect(rand()*w,sea+v*200,rand()*(13+v*38),.45+rand(),i%2?'#fcc9e020':'#171f4735');
  }
  // 临水建筑、岸灯和细碎的倒影。
  for (let x=0; x<w;) {
    const side=Math.abs(2*x/w-1), a=scale*(5+rand()*14);
    if(side>.22) {
      const h=scale*(5+rand()*41*side), y=sea-h;
      rect(x,y,a,h,'#2e2b53');
      if(rand()<.3) rect(x+a*.24,y-5,a*.44,6,'#2e2b53');
      for(let u=2; u<a-1; u+=3.5) for(let v=3; v<h; v+=4) {
        if(rand()>.55) rect(x+u,y+v,1.6,1.8,rand()<.65?'#ffc592':'#aa94c9');
      }
      rect(x,sea-3,a+1,4,'#282648');
      if(rand()<.66) {
        light(x,sea-2,10,'#ffad5340');
        rect(x,sea-3,2,1.8,'#ffe5ae');
        shimmer(x,sea+1,12+rand()*65,a,'#ffc79061');
      }
    }
    x+=a+1;
  }

  // 透视下桥面、吊索和桥塔按同一消失点缩小。
  const navy='#1c2141', gold='#ffdb97', span=.152*w;
  const level=(x,h)=>sea-h*(1-x/(.405*w))*scale;
  for (let i=-1; i<=1; ++i) {
    const x0=(.074+.152*i)*w;
    const n=Math.ceil(span/(11*scale));
    const cable=[];
    for(let k=0; k<=n; ++k) {
      const t=k/n, x=x0+span*t, y=level(x,206-469*t*(1-t));
      cable.push([x,y]);
      path('#252344aa',[[x,y],[x,level(x,55)]],.9*scale);
      rect(x-1,y-1,2,2,gold);
    }
    path('#352747',cable,2*scale);
    path('#ffd595',cable,scale);
  }
  for(const u of [.074,.226,.378]) {
    const x=u*w, a=scale*(1-u/.405), y=level(x,220);
    rect(x-7*a,y,14*a,sea-y+11*a,navy);
    rect(x+3*a,y,3*a,sea-y,'#915368');
    rect(x-11*a,y+9*a,22*a,7*a,navy);
    rect(x-15*a,sea,30*a,15*a,navy);
    light(x,y,14*a,'#ff8a5bb0');
    rect(x-1.4*a,y-2*a,3*a,3*a,'#fff4c4');
    shimmer(x,sea+15*a,166*a,36*a,'#17193299');
  }
  path(navy,[[0,level(0,58)],[w*.405,sea],[0,level(0,44)]]);
  path('#f5aa79',[[0,level(0,58)],[w*.405,sea]],1.7*scale);
  for(let x=0; x<w*.37; x+=12*scale) {
    const y=level(x,65);
    rect(x,y,1,level(x,58)-y,navy);
    light(x,y,6,'#ff9f5470'); rect(x-1,y-1,2,2,gold);
  }

  // 右岸灯塔，暖光扫向海湾。
  const x=w*.895;
  c.save(); c.translate(x,sea-33*scale); c.scale(scale,scale);
  const beam=gradient(c.createLinearGradient(0,0,-310,0),[[0,'#ffe9ae65'],[1,'#ffc58b00']]);
  path(beam,[[0,-106],[-310,-133],[-310,-63],[0,-99]]);
  path('#242041',[[-26,1],[-14,-87],[14,-87],[26,1]]);
  for(let j=0;j<4;j++){
    const u=13+j*2.4, v=-86+j*21;
    path(j%2?'#dc5552':'#ffdba2',[[-u,v],[u,v],[u+2.4,v+21],[-u-2.4,v+21]]);
    rect(-5,v+6,5,9,j%2?'#ffdb91':'#784055');
  }
  path('#251e4b80',[[1,-86],[14,-86],[24,0],[2,0]]);
  rect(-20,-91,40,6,navy);
  rect(-13,-113,26,22,navy);
  rect(-10,-110,20,16,'#ff9144');
  rect(-20,-116,40,5,navy);
  path('#a33b51',[[-19,-116],[0,-132],[19,-116]]);
  rect(-1,-143,2,13,navy);
  light(0,-102,70,'#ff9c375d');
  light(0,-102,32,'#ffc759ba');
  rect(-6,-109,12,14,'#fff6b9');
  c.restore();
  const coast=[[.751,32],[.774,24],[.786,13],[.8,12],[.83,-12],[.846,-14],
    [.862,-28],[.881,-34],[.919,-34],[.93,-29],[.952,-35],[.97,-35],[1,-28]];
  path('#191d3f',coast.concat([[1,34],[.905,31],[.806,33]])
    .map(([u,v])=>[w*u,sea+v*scale]));
  c.save(); c.translate(x,sea-33*scale); c.scale(scale,scale);
  rect(20,-19,33,22,navy);
  path('#963f51',[[16,-18],[24,-29],[46,-29],[56,-18]]);
  rect(41,-36,4,11,navy);
  for (const u of [28,36,44]) rect(u,-13,4,6,gold);
  c.restore();
  for(let i=0;i<25;i++) {
    const u=.78+rand()*.22;
    rect(w*u,sea+scale*(32+rand()*3),13*scale,1,'#211d40ce');
  }
  shimmer(x,sea+36*scale,135*scale,45*scale,'#ffc87882');
}

// 烟花以画布短边为单位。所有轨迹按时间解析计算，掉帧或转屏后仍在同一时刻。
function createFireworks(canvas, reduced) {
  const c = canvas.getContext('2d');
  if (!c) return {play() {}, stop() {}};
  const rand = Math.random, tau = Math.PI * 2;
  const saturate = n => Math.max(0, Math.min(n, 1));
  let width, height, unit, shade, frame, timer, shows = [];

  // 暖金、玫红、冰蓝、紫藤。复用离屏光斑，粒子不使用逐帧阴影模糊。
  const lights = ['#ffb04e', '#ff568e', '#4adfff', '#be8cff', '#fff1bc'].map(color => {
    const sprite = document.createElement('canvas');
    sprite.width = sprite.height = 64;
    const brush = sprite.getContext('2d');
    const glow = brush.createRadialGradient(32, 32, 0, 32, 32, 32);
    glow.addColorStop(0, '#ffffef');
    glow.addColorStop(.09, '#fff9dc');
    glow.addColorStop(.18, color);
    glow.addColorStop(.38, color+'69');
    glow.addColorStop(1, color+'00');
    brush.fillStyle = glow;
    brush.fillRect(0, 0, 64, 64);
    return {color, sprite};
  });
  function glow(x,y,r,light,alpha) {
    c.globalAlpha = alpha;
    c.drawImage(light.sprite,x-r,y-r,2*r,2*r);
  }
  function fit() {
    width = canvas.clientWidth || innerWidth;
    height = canvas.clientHeight || innerHeight;
    unit = Math.min(width, height, 1080);
    const dpr = Math.min(devicePixelRatio || 1, 2, Math.sqrt(2600000/(width*height)));
    canvas.width = Math.round(width*dpr);
    canvas.height = Math.round(height*dpr);
    c.setTransform(dpr,0,0,dpr,0,0);
    c.lineCap = 'round';
    shade = c.createLinearGradient(0,0,0,height);
    shade.addColorStop(0,'#100d2b96');
    shade.addColorStop(.48,'#100d2b85');
    shade.addColorStop(1,'#100d2b24');
    if (reduced && shows.length) draw(performance.now());
  }

  // t 为绽放时刻。外圈同色，内层火星有纵深和不同的熄灭时间。
  function shell(t,x,y,r,color,willow=false) {
    const count = Math.round((unit < 550 ? 66 : 104) * Math.min(1, r/.18));
    const rays = [];
    for (let i=0; i<count; i++) {
      const a = (i+rand()*.7)*tau/count, outer = i%2===0;
      const speed = outer ? .91+rand()*.14 : .21+rand()*.62;
      rays.push({
        dx:Math.cos(a)*speed, dy:Math.sin(a)*speed,
        light:lights[outer || rand()<.43 ? color : rand()<.6 ? 4 : 0],
        size:.65+rand()*.62, life:(willow?1.84:1.38)*(.59+rand()*.41),
        gravity:(willow ? .265 : .155)*(.77+rand()*.43)
      });
    }
    return {t,x,y,r,willow,rays,light:lights[color]};
  }
  function rocket(f,age,opening) {
    const progress = 1+age/.54;
    if (progress<0) return;
    const x0 = width*(opening ? .5 : (f.x+.5)*.5), y0 = height*(opening ? .58 : 1.02);
    for (let i=20; i>=0; i--) {
      const p = progress-i*.015;
      if (p<0) continue;
      const x = x0+(width*f.x-x0)*p+(i%3-1)*i*.18;
      const y = y0+(height*f.y-y0)*(1-(1-p)**2);
      glow(x,y,i===0?15:8-i*.24,lights[i<2?4:0],1-i/21);
    }
  }
  function flower(f,age,fade) {
    const x = width*f.x, y = height*f.y, radius = unit*f.r;
    const reach = 1-Math.exp(-3.3*age);
    if (age<.31) glow(x,y,radius*.46+10,f.light,.8*(1-age/.31)*fade);
    for (const ray of f.rays) {
      if (age>=ray.life) continue;
      const alpha = saturate((ray.life-age)*2.65)*fade;
      const dx = radius*ray.dx, dy = radius*ray.dy, g = radius*ray.gravity;
      const px = x+dx*reach, py = y+dy*reach+g*age*age;
      const tail = ray.size*(f.willow ? .26 : .15);
      // 抛物线尾迹分段减淡，垂柳在下落时逐渐拉长。
      c.strokeStyle = ray.light.color;
      c.lineWidth = ray.size*(unit<550?1:1.45);
      let tx = px, ty = py;
      for (let j=1; j<=3; j++) {
        const u = Math.max(0,age-tail*j*.55), k = 1-Math.exp(-3.3*u);
        c.beginPath();
        c.moveTo(tx,ty);
        tx = x+dx*k;
        ty = y+dy*k+g*u*u;
        c.lineTo(tx,ty);
        c.globalAlpha = alpha*(4-j)*.26;
        c.stroke();
        if (!u) break;
      }
      glow(px,py,ray.size*(unit<550?5.5:7),ray.light,alpha);
      if (ray.size>1.14 && age>.16) {
        const glint = .6+.4*Math.sin(16*age+dx);
        glow(tx,ty,6,lights[4],alpha*glint);
        if (f.willow) glow((tx+px)*.5,(ty+py)*.5,4,lights[4],alpha*(1-glint));
      }
    }
  }

  function stop() {
    cancelAnimationFrame(frame);
    clearTimeout(timer);
    window.removeEventListener('resize',fit);
    shows = [];
    if (canvas.width>1) canvas.width = canvas.height = 1;
  }
  function draw(now) {
    shows = shows.filter(s => now<s.end);
    if (!shows.length) { stop(); return; }
    c.clearRect(0,0,width,height);
    let dim = 0;
    for (const s of shows) {
      s.time = reduced ? 1.25 : (now-s.start)/1000;
      s.fade = reduced ? 1 : saturate((s.end-now)/480);
      if (!s.opening) dim = Math.max(dim, saturate(s.time*3)*s.fade);
    }
    if (dim) {
      c.fillStyle = shade;
      c.globalAlpha = dim*(reduced ? .55 : 1);
      c.fillRect(0,0,width,height);
    }
    for (const s of shows) {
      for (const f of s.shells) {
        const age = s.time-f.t;
        if (age<0) {
          if (!reduced) rocket(f,age,s.opening);
        } else if (age<1.85) flower(f,age,s.fade);
      }
    }
    if (!reduced) frame = requestAnimationFrame(draw);
  }
  function play(opening=false) {
    const start = performance.now();
    if (shows.length && start-shows[shows.length-1].start<700) return;
    if (reduced || opening) stop();
    if (!shows.length) {
      fit();
      window.addEventListener('resize',fit);
    }
    const hue = Math.floor(rand()*4);
    // 竖屏没有足够的侧边留白，把主烟花移到标题上方。
    const portrait = width < height*.83;
    const high = portrait ? .103 : .24;
    const side = portrait ? .155 : .215;
    const shells = opening ? [
      shell(0,.5,.58,.14,0), shell(.56,side,high,.19,1),
      shell(.84,1-side,high-.014,.19,2), shell(1.46,.11,.5,.108,0),
      shell(1.9,.51,portrait ? .072 : .118,.13,0), shell(2.21,.88,.46,.12,3),
      shell(2.62,side+.04,high,portrait ? .19 : .244,2,true),
      shell(2.98,.96-side,high+.01,portrait ? .19 : .25,0,true)
    ] : [
      shell(.54,.2+rand()*.1,.22+rand()*.13,.215,hue),
      shell(.81,.7+rand()*.1,.19+rand()*.14,.19,(hue+1)%4),
      shell(1.18,.43+rand()*.14,.28,.246,0,true),
      shell(1.49,rand()<.5 ? .14 : .86,.47,.125,(hue+2)%4)
    ];
    if (shows.length===2) shows.shift();
    shows.push({shells,start,opening,end:start+(opening?4900:3080)});
    cancelAnimationFrame(frame);
    draw(start);
    if (reduced) timer = setTimeout(stop,1200);
  }
  return {play,stop};
}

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
