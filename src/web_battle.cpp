// 工作台的独立彩蛋，使用原生 Canvas 和 Web Audio 效果音。
#include "assets.hpp"
#include "boss_art.hpp"

namespace ssg {
std::string battleCss() {
    return R"CSS(
/* 工作台里的游戏入口 */
.desk-intro {z-index:1}
#launch-battle {
  display:inline-flex;margin-top:10px;padding:0 11px;min-height:44px;
  font:700 .94rem var(--mono),"Microsoft YaHei",sans-serif;
  background:#ffd486;color:#261e39;border:2px solid #211c35;
  box-shadow:inset 0 3px #fff3bd,inset 0 -4px #eaa261,3px 3px #211c35;
}
#launch-battle span {color:inherit}
#launch-battle svg:last-child {width:15px}
#launch-battle:hover {background:#ffe2a4;transform:translateY(-2px)}
#launch-battle:active {transform:translateY(2px)}
#launch-battle:focus-visible {outline-color:#ffeb9f}

/* 战斗界面在网站的两种主题下均保持夜色。 */
#battle {
  color-scheme:dark;--ink:#151428;--ice:#95f9ee;--amber:#ffda87;
  color:#fff6e6;font:1rem/1.4 var(--mono),"Microsoft YaHei",sans-serif;
  width:min(724px,96vw,calc((100dvh - 226px)*1.48));min-width:min(96vw,340px);
  max-width:96vw;max-height:97dvh;margin:auto;padding:0;
  background:var(--ink);border:2px solid #ad9ed5;border-radius:8px;
  box-shadow:0 20px 90px #09091c88;user-select:none;overflow:auto;
}
#battle::backdrop {background:#100f22d9;backdrop-filter:blur(6px)}
#battle :focus-visible {outline:2px solid #fff;outline-offset:1px}
#battle canvas {display:block;width:100%;height:auto;image-rendering:pixelated}
.game-bar,.game-bar h2,.boss-stats,.crew,.orders {display:flex;align-items:center}
.game-bar {min-height:46px;padding:0 5px 0 15px;background:#292641;border-bottom:2px solid #100f22}
.game-bar h2 {gap:8px;color:var(--amber);font-size:1.04rem;letter-spacing:.03em;margin-right:auto}
.game-bar button {width:44px;color:#ded5f1;flex:none}
.game-bar button:disabled {opacity:.33;cursor:default}
.game-bar button:enabled:hover {color:var(--amber);background:#ffffff0e}
.game-bar .slash,#sound[aria-pressed=false] path:first-child {opacity:.24}
#sound[aria-pressed=true] .slash {display:none}
#sound[aria-pressed=false] .slash {opacity:1}
#turn {margin:0 10px;color:#d8caee;font-size:.87rem}
#guardian {background:#39325f;aspect-ratio:360/123}
.boss-stats,.crew {gap:12px;padding:13px 18px;font-size:1rem}
.boss-stats b,.crew b {letter-spacing:.03em}
.boss-stats {background:#25223e;border-bottom:1px solid #484064}
.gauge {height:11px;background:#0e0d1e;position:relative;flex:1;overflow:hidden}
.gauge i {display:block;height:100%;background:#ff8e76;box-shadow:inset 0 3px #ffffff47;transition:width .16s}
.gauge::after {content:"";position:absolute;inset:0;background:repeating-linear-gradient(90deg,transparent 0 calc(10% - 2px),#181628 0 10%)}
#player-fill {background:var(--ice)}
#boss-life,#player-life {font-weight:bold;font-variant-numeric:tabular-nums}
.tones {margin-left:9px;color:var(--ice);white-space:nowrap;font-size:.9rem}
#tuned {font-size:1rem}
.game-console {padding:15px 16px 11px;min-width:0}
.sea {position:relative;isolation:isolate;border:2px solid #afa2d2;background:#161a35;touch-action:none;overflow:hidden}
#arena {aspect-ratio:340/116;touch-action:none}
#battle[data-mode=wave] .sea {border-color:var(--ice)}
#battle[data-mode=aim] .sea {border-color:var(--amber);cursor:pointer}
#battle[data-mode=wave] #arena {cursor:crosshair}
.transmission {position:absolute;inset:0;display:flex;align-items:center;justify-content:center;flex-direction:column;gap:9px;padding:6px 12px;text-align:center;background:linear-gradient(90deg,#12172c44,#12172cbb,#12172c44);pointer-events:none}
.transmission b {font-size:clamp(1.12rem,2.6vw,1.55rem);color:var(--amber);letter-spacing:.06em}
.transmission p {color:#fff7e9;font-size:1.04rem;text-wrap:balance}
.transmission small {color:var(--ice);font-size:.9rem;text-wrap:balance}
#battle[data-mode=wave] .transmission,#battle[data-mode=aim] .transmission {display:none}
#battle[data-mode=paused] .transmission {background:#14132bed}
#wave-time {position:absolute;inset:auto 0 0;background:#9dfff2;height:3px;transform-origin:left;pointer-events:none}
.crew {padding:13px 1px}
.crew .gauge {max-width:32%}
#wave-label {margin-left:auto;font-size:.94rem;color:var(--amber);text-align:right}
.orders {gap:10px}
.orders button {
  flex:1;min-width:0;padding:0 5px;min-height:51px;
  border:2px solid #655e91;box-shadow:inset 0 -4px #272341;
  background:#343154;font-weight:700;color:#fff9ee;letter-spacing:.03em;
}
.orders button svg {width:19px;height:19px;flex:none;color:#ffce8c}
.orders button:enabled:is(:hover,.chosen) {color:#211b34;background:var(--amber);border-color:#fff1b9;box-shadow:inset 0 -4px #db9154}
.orders button:enabled:is(:hover,.chosen) svg {color:inherit}
.orders button:active {transform:translateY(2px)}
.orders button:disabled {opacity:.6;cursor:default}
#tips {font-size:.875rem;text-align:center;color:#cec4e5;padding-top:10px;min-height:30px}
@media (max-width:650px),(max-height:735px) {
  .game-console {padding:10px}
  .transmission {gap:5px;padding:4px 7px}
  .transmission b {font-size:1.06rem}
  .transmission p {font-size:.91rem}
  .transmission small {font-size:.815rem}
  .game-bar {padding-left:10px;min-height:44px}
  .game-bar h2 {font-size:.93rem}
  #turn {font-size:.78rem;margin:0 4px}
  .boss-stats,.crew {gap:7px;font-size:.89rem;padding:10px}
  .crew {padding-inline:1px}
  .tones,#tuned,#wave-label {font-size:.82rem}
  .tones {margin-left:2px}
  .orders {gap:6px}
  .orders button {font-size:.92rem;gap:5px;min-height:46px}
  .orders button svg {width:16px;height:16px}
  #tips {font-size:.8rem;padding-top:8px}
}
@media (max-width:420px) {
  .orders button svg {display:none}
  .game-console {padding:8px}
  #arena {min-height:112px}
  .crew .gauge {max-width:24%}
  .boss-stats,.crew {gap:6px;font-size:.82rem}
  #wave-label,.tones,#tuned {font-size:.77rem}
  .transmission p {font-size:.86rem}
}
@media (max-width:350px) {
  .game-bar h2 svg {display:none}
  .orders button {font-size:.85rem}
  .transmission {gap:3px}
  .transmission small {font-size:.765rem}
}
@media (orientation:landscape) and (max-height:555px) and (min-width:550px) {
  #battle {width:min(96vw,calc((100dvh - 196px)*4.9));min-width:96vw}
  .game-layout {display:grid;grid-template-columns:39% 61%;align-items:center}
  .boss-stats {flex-wrap:wrap;margin-top:3px}
  .boss-stats .gauge {min-width:45px}
  .boss-stats .tones {flex-basis:100%}
  .game-console {padding:7px 10px}
  .crew {padding-block:5px}
  #arena {max-height:calc(94dvh - 194px)}
  #tips {min-height:22px;padding-top:4px}
  .orders button {min-height:44px}
}
)CSS";
}

std::string battleJs() {
    return std::string(R"JS(/* 由 src/web_battle.cpp 和 src/boss_art.hpp 生成 */
(() => {
  'use strict';
)JS") + kBossArt + R"JS(
  const game = document.getElementById('battle');
  const $ = selector => game.querySelector(selector);
  const portrait = $('#guardian').getContext('2d');
  const arena = $('#arena');
  const pen = arena.getContext('2d');
  const W = arena.width, H = arena.height;
  const clamp = (v,lo,hi) => Math.max(lo,Math.min(hi,v));
  const held = new Set();
  const motion = !document.documentElement.classList.contains('motion-auto') ||
    !matchMedia('(prefers-reduced-motion: reduce)').matches;
  const onTouch = matchMedia('(pointer: coarse)').matches;
  const menuHint = onTouch ? '点选指令，拖动小船避开攻击' : '方向键选择 · 空格 / Z 确认 · P 暂停';
  const maxLife = 24, maxBoss = 100;
  const patterns = ['浮标雨','横扫港口','追踪光弹','交叉潮汐'];
  const warning = ['在下落的浮标之间穿行','顺着航道，钻过每排浪墙的缺口','炮口会瞄准你，发射后再变向','看清红色预警，避开光束和浮标'];
  let time, mode, previous, elapsed, lastFrame, animation, player, boss, turn;
  let wave, duration, charge, next, tuning, beacon, bolts, beams, sparks, steer, volley;
  let aim, feedback, shield, supply, calm, stagger, sound = true, audio;
  let commands = [], selection = 0, lastArt = -1;
  const phase = () => boss <= 50 || calm >= 2 ? 2 : 1;
  const live = () => ['choose','aim','radio','wave'].includes(mode);

  // 只在用户操作后创建短促的合成反馈音，不播放背景音乐。
  function beep(hz, end, seconds = .085, shape = 'square', volume = .025) {
    if (!sound || !window.AudioContext) return;
    try {
      if (!audio) audio = new AudioContext();
      if (audio.state === 'suspended') audio.resume().catch(() => {});
      const start = audio.currentTime, osc = audio.createOscillator(), gain = audio.createGain();
      osc.type = shape;
      osc.frequency.setValueAtTime(hz,start);
      osc.frequency.exponentialRampToValueAtTime(end,start+seconds);
      gain.gain.setValueAtTime(volume,start);
      gain.gain.exponentialRampToValueAtTime(.0001,start+seconds);
      osc.connect(gain).connect(audio.destination);
      osc.start(start); osc.stop(start+seconds);
    } catch (_) { sound = false; $('#sound').setAttribute('aria-pressed','false'); }
  }

  function say(title, line, note='') {
    $('#radio-title').textContent = title;
    $('#radio-text').textContent = line;
    $('#radio-sub').textContent = note;
  }
  function setMode(value) {
    mode = value; game.dataset.mode = value; elapsed = 0;
    held.clear(); steer = null;
    $('#wave-time').hidden = value !== 'wave';
    $('#pause').disabled = !live() && value !== 'paused';
    $('#pause').setAttribute('aria-label', value === 'paused' ? '继续' : '暂停');
    $('#pause').title = value === 'paused' ? '继续 (P)' : '暂停 (P)';
    $('#pause path').setAttribute('d',value === 'paused' ? 'M7 5v14l11-7Z' : 'M8 5v14m8-14v14');
    lastArt = -1;
  }
  function hud() {
    $('#player-life').textContent = player.hp + '/' + maxLife;
    $('#boss-life').textContent = boss + '/' + maxBoss;
    $('#player-fill').style.width = player.hp / maxLife * 100 + '%';
    $('#boss-fill').style.width = boss / maxBoss * 100 + '%';
    $('#tuned').textContent = '◆'.repeat(calm) + '◇'.repeat(3-calm);
    $('#turn').textContent = mode === 'intro' ? '夜航' : '回合 ' + Math.max(1,turn);
  }
  const icons = {
    fire:'M4 20 18 6M12 5l8-1-1 8M4 13l7 7',
    tune:'M2 12h4l3-8 5 16 3-8h5',
    repair:'M9 3h6v6h6v6h-6v6H9v-6H3V9h6Z',
    shield:'M12 2 3 6v6q1 6 9 10 8-4 9-10V6Z',
    start:'M7 4v16l13-8Z',
    again:'M5 4v6h6M5 10a8 8 0 1 1 1 8',
    quit:'M20 12H4m6-6-6 6 6 6'
  };
  function select(i) {
    selection = i;
    commands.forEach((item,j) => item.button.classList.toggle('chosen', j===i));
  }
  function orders(list, tip) {
    const host = $('.orders');
    host.replaceChildren();
    $('#tips').textContent = tip;
    commands = list.map(([icon,label,run,disabled], i) => {
      const button = document.createElement('button');
      const svg=document.createElementNS('http://www.w3.org/2000/svg','svg');
      const path=document.createElementNS(svg.namespaceURI,'path');
      svg.setAttribute('viewBox','0 0 24 24');
      svg.setAttribute('aria-hidden','true');
      path.setAttribute('d',icons[icon]); svg.append(path);
      button.append(svg,label); button.disabled = !!disabled;
      button.onclick = () => { select(i); run(); };
      button.onfocus = () => select(i);
      host.append(button);
      return {button,run};
    });
    select(0);
  }

  function reset() {
    turn=1; time=0; calm=0; supply=2; boss=maxBoss; shield=0; stagger=0;
    player={x:W/2,y:H/2,hp:maxLife,inv:0};
    sparks=[]; bolts=[]; beams=[]; beacon=null; feedback=''; charge=0; tuning=false;
    setMode('intro'); hud();
    say('灯塔发来了拦截信号','击破守卫，或收集 3 枚信标唤醒它。','橙色会伤船，青色菱形是信标。');
    $('#wave-label').textContent = '港口封锁中';
    orders([['start','开始夜航',start]],onTouch?'点按钮出招 · 在海域内拖动小船':'方向键 / WASD 移动 · 空格 / Z 确认');
  }
  function start() { beep(300,650); choose(); }
  function choose() {
    setMode('choose'); hud();
    wave=(turn-1)%patterns.length;
    $('#wave-label').textContent = '第 ' + phase() + ' 阶段';
    say(turn===1?'守卫挡住了航道':feedback || '你躲过了这一轮',
        '下一波 · ' + patterns[wave],
        '开火瞄准中心，调频可召唤信标。');
    orders([['fire','开火',fire],['tune','调频',()=>respond('tune')],
            ['repair','修复 ×' + supply,()=>respond('repair'),!supply || player.hp===maxLife]],menuHint);
  }
  function fire() {
    setMode('aim'); aim=0; beep(400,500);
    $('#wave-label').textContent='瞄准金色区域';
    orders([['fire','发射',strike]],onTouch?'游标到达中间时，点海域或发射':'游标到达中间时，按空格或点击发射');
  }
  function strike() {
    if (mode!=='aim') return;
    const accuracy=Math.abs(aim-.5);
    const damage=accuracy<.055?36:accuracy<.14?28:accuracy<.29?22:14;
    boss=Math.max(0,boss-damage); stagger=.5;
    beep(710,58,.24,'sawtooth',.045);
    hud();
    if (boss===0) { finish('clear'); return; }
    feedback=(damage===36?'精准命中':'炮击命中') + '  −' + damage;
    respond('fire');
  }
  function respond(action) {
    tuning=action==='tune';
    if (tuning) { feedback='调频中，接住青色菱形'; beep(410,950,.16,'sine',.09); }
    if (action==='repair') {
      const restore=Math.min(12,maxLife-player.hp);
      if (!supply || restore===0) return;
      player.hp+=restore; supply--; feedback='船体已修复  +' + restore;
      beep(320,740,.23,'triangle',.09);
    }
    setMode('radio'); hud();
    $('#wave-label').textContent = '守卫蓄力中';
    say(feedback,patterns[wave],warning[wave]);
    orders([['shield','准备躲避',beginWave]],onTouch?'在海域拖动小船 · 每轮可开盾一次':'方向键 / WASD 躲避 · 每轮可开盾一次');
  }
  function beginWave() {
    if (mode!=='radio') return;
    setMode('wave');
    duration=phase()===1?5.8:6.5; next=.3; volley=0;
    player.x=W/2; player.y=H/2; player.inv=0;
    bolts=[]; beams=[]; sparks=[]; charge=1; shield=0;
    feedback=''; beacon=tuning?{x:turn%2?W*.72:W*.28,y:turn%3?H*.36:H*.7}:null;
    $('#wave-label').textContent=patterns[wave];
    $('#wave-time').style.transform='scaleX(1)';
    orders([['shield','启动护盾',protect]],onTouch?'拖动小船 · 护盾持续 1.4 秒':'方向键移动 · 空格开盾 · P 暂停');
  }
  function protect() {
    if (!charge || mode!=='wave') return;
    charge=0; shield=1.4; beep(240,630,.2,'triangle',.07);
    orders([['shield','护盾生效中',()=>{},true]],onTouch?'继续拖动小船':'继续用方向键 / WASD 移动');
  }
  function finish(result) {
    setMode(result); hud();
    $('#wave-label').textContent = '夜航结束';
    const victory=result!=='sunk';
    if (result==='clear') say('突破封锁','守卫收起双爪，航道重新亮了起来。','结局 · 破浪者');
    if (result==='friend') say('收到回信了','灯塔猫认出了你的船，陪你慢慢入港。','结局 · 港湾之友');
    if (result==='sunk') say('小船返航','信号没有消失，再尝试一次吧。','留意预警线，危险时开启护盾。');
    beep(victory?380:220,victory?1000:45,.48,'triangle',.09);
    orders([['again',victory?'再来一局':'重新挑战',()=>{reset();start();}],['quit','回工作台',()=>game.close()]],'');
  }
  function pause() {
    if (mode==='paused') {
      const saved=previous;
      setMode(saved.mode); elapsed=saved.elapsed;
      $('.transmission').replaceWith(saved.message);
      $('#wave-label').textContent=saved.label;
      $('.orders').replaceWith(saved.buttons);
      commands=saved.commands;select(saved.selected);
      $('#tips').textContent=saved.tip;
      previous=null;
      return;
    }
    if (!live()) return;
    previous={mode,elapsed,selected:selection,commands,tip:$('#tips').textContent,
      label:$('#wave-label').textContent,message:$('.transmission').cloneNode(true),
      buttons:$('.orders')};
    $('.orders').replaceWith(previous.buttons.cloneNode(false));
    setMode('paused'); $('#wave-label').textContent='暂停';
    say('已暂停','守卫正等你回来。');
    orders([['start','继续',pause],['again','重新开始',()=>{reset();start();}],['quit','退出',()=>game.close()]],'');
  }

  function burst(x,y,color) {
    if (!motion) return;
    for (let i=0;i<12;i++) {
      const a=i*Math.PI/6;
      sparks.push({x,y,vx:Math.cos(a)*54,vy:Math.sin(a)*54,ttl:.32,color});
    }
  }
  function hit() {
    if (player.inv>0 || shield>0) return;
    player.hp=Math.max(0,player.hp-3);
    player.inv=.92;
    burst(player.x,player.y,'#ff976b'); beep(160,54,.17,'sawtooth',.05); hud();
    if (!player.hp) finish('sunk');
  }
  function attack() {
    const hot=phase()===2;
    const speed=hot?1.22:1;
    const shot=(x,y,vx,vy,r=4)=>bolts.push({x,y,vx:vx*speed,vy:vy*speed,r});
    // 同排的浮标有可预判的间距，第二阶段速度加快。
    if (wave===0 || wave===3) {
      const gap=wave===0?41:60;
      const offset=(volley*19+9)%gap;
      for(let x=offset;x<W;x+=gap) shot(x,-6,volley%2?-7:7,58,4);
      if(wave===3) {
        const horizontal=volley%2===1;
        const origin=horizontal?player.y:player.x;
        beams.push({horizontal,origin,age:0});
      }
      next+=(wave===0?.81:1.19)/speed;
    } else if (wave===1) {
      const gapCenter=[.25,.72,.44,.8,.4][volley%5]*H;
      const fromLeft=volley%2===0;
      for(let y=4;y<H;y+=11) {
        if(Math.abs(y-gapCenter)>22) shot(fromLeft?-4:W+4,y,fromLeft?105:-105,0,4);
      }
      next+=1.5/speed;
    } else {
      const x=[40,W-40,W*.5][volley%3], y=volley%2?H+3:-3;
      const angle=Math.atan2(player.y-y,player.x-x);
      for (let i=-2;i<=2;i++) {
        const a=angle+i*.24;
        shot(x,y,Math.cos(a)*86,Math.sin(a)*86,3.5);
      }
      next+=.68/speed;
    }
    volley++;
  }
  function stepWave(dt) {
    const wasProtected=shield>0;
    shield=Math.max(0,shield-dt);
    if (wasProtected && !shield) {
      orders([['shield','本轮护盾已用',()=>{},true]],onTouch?'继续拖动小船':'继续用方向键 / WASD 移动');
    }
    player.inv=Math.max(0,player.inv-dt);
    let dx=Number(held.has('right'))-Number(held.has('left'));
    let dy=Number(held.has('down'))-Number(held.has('up'));
    if (steer) { dx=steer.x-player.x;dy=steer.y-player.y; }
    const length=Math.hypot(dx,dy);
    if (length) {
      const d=steer?Math.min(dt*270,length):dt*131;
      player.x=clamp(player.x+dx*d/length,7,W-7);
      player.y=clamp(player.y+dy*d/length,7,H-7);
    }
    if (beacon && Math.hypot(player.x-beacon.x,player.y-beacon.y)<13) {
      burst(beacon.x,beacon.y,'#72fff0'); beacon=null; calm++;
      feedback='收到信标 · '+calm+'/3'; $('#wave-label').textContent=feedback;
      beep(520,1040,.25,'sine',.1); hud();
      if (calm===3) {finish('friend');return;}
    }
    if (elapsed>=next && elapsed<duration-.72) attack();
    for(const b of bolts) {
      b.x+=b.vx*dt; b.y+=b.vy*dt;
      if ((b.x-player.x)**2+(b.y-player.y)**2<(b.r+3.25)**2) {
        hit();
        if(mode!=='wave') return;
      }
    }
    bolts=bolts.filter(b=>b.x>=-10&&b.x<=W+10&&b.y>=-10&&b.y<=H+10);
    for(const beam of beams) {
      beam.age+=dt;
      if (beam.age>=.86 && Math.abs((beam.horizontal?player.y:player.x)-beam.origin)<10) {
        hit();
        if(mode!=='wave') return;
      }
    }
    beams=beams.filter(b=>b.age<1.12);
    for (const p of sparks) {p.ttl-=dt;p.x+=p.vx*dt;p.y+=p.vy*dt;}
    sparks=sparks.filter(p=>p.ttl>0);
    $('#wave-time').style.transform='scaleX('+Math.max(0,1-elapsed/duration)+')';
    if(elapsed>=duration) {
      if (beacon) feedback='信标飘走了，再试一次';
      if (!feedback) feedback=player.hp<=9?'船体受损，注意补给':'穿过了这一波';
      turn++; choose();
    }
  }

  function rect(x,y,w,h,c) {
    pen.fillStyle=c;pen.fillRect(Math.round(x),Math.round(y),Math.round(w),Math.round(h));
  }
  function drawArena() {
    rect(0,0,W,H,'#141731');
    for (let y=7;y<H;y+=12) for(let x=6;x<W;x+=12) rect(x,y,1,1,'#3e3b63');
    for (let i=0;i<10;i++) {
      const x=(i*109+(motion?time*6:0))%380-22;
      const y=5+(i*37)%108;
      rect(x,y,13,1,'#2d3053'); rect(x+9,y+2,10,1,'#2d3053');
    }
    if (mode==='aim') {
      const x=17+aim*306;
      rect(15,37,310,42,'#675781'); rect(17,39,306,38,'#2b294c');
      rect(81,39,178,38,'#525177'); rect(127,39,86,38,'#af664f');
      rect(153,39,34,38,'#ffce76');
      for(let i=0;i<=16;i++) {
        rect(18+i*19,40,1,5,'#181933');rect(18+i*19,71,1,5,'#181933');
      }
      rect(169,36,2,44,'#fff0ac');
      rect(x-3,29,7,58,'#171630'); rect(x-1,28,3,60,'#ffffff');
      for(let i=0;i<5;i++) {rect(x-6+i,21+i,13-i*2,1,'#a0fff1');rect(x-6+i,94-i,13-i*2,1,'#a0fff1');}
    }
    if (mode!=='wave') return;
    for(const b of beams) {
      const line=(d,w,c)=>b.horizontal?rect(0,b.origin+d,W,w,c):rect(b.origin+d,0,w,H,c);
      if (b.age<.86) {
        line(-7,14,'#ed476633');line(-7,1,'#ff758b');line(7,1,'#ff758b');
        for (let i=0;i<(b.horizontal?W:H);i+=10) {
          if (b.horizontal) rect(i,b.origin,6,1,'#ffb875');
          else rect(b.origin,i,1,6,'#ffb875');
        }
      } else { line(-7,14,'#ff5c6b');line(-4,8,'#ffbd84');line(-1,3,'#fff5d3'); }
    }
    for(const b of bolts) {
      const x=b.x,y=b.y;
      rect(x-3,y-4,6,8,'#ff684e');rect(x-4,y-3,8,6,'#ff684e');
      rect(x-3,y-2,6,4,'#ffab58');rect(x-2,y-3,4,6,'#ffab58');rect(x-2,y-2,3,3,'#fff0ad');
    }
    if(beacon) {
      const {x,y}=beacon;
      for (let i=-8;i<=8;i++) {
        const d=8-Math.abs(i);
        rect(x-d,y+i,d*2+1,1,'#68fbde');
        if(d>2)rect(x-d+3,y+i,d*2-5,1,'#238799');
      }
      rect(x-1,y-3,3,7,'#d3fff4');rect(x-3,y-1,7,3,'#d3fff4');
    }
    for (const p of sparks) rect(p.x,p.y,2,2,p.color);
    const {x,y}=player;
    if (shield>0||player.inv>0) {
      pen.strokeStyle=shield>0?'#8cffee':'#ffafbf';
      pen.lineWidth=shield>0?2:1;
      pen.beginPath();pen.arc(x,y,shield>0?13:10,0,Math.PI*2);pen.stroke();
    }
    // 小船的判定点在船身中央，桅杆与船头不计入碰撞。
    rect(x-6,y-1,13,3,'#fff7da');rect(x-4,y+2,9,2,'#8fdcff');
    rect(x-1,y-7,2,6,'#fff7da');rect(x+1,y-7,5,3,'#8cffee');
    rect(x-1,y-1,3,3,player.inv>0?'#f89593':'#367fdf');
    rect(x-8,y+5,5,1,'#82c3ff');rect(x+2,y+5,6,1,'#82c3ff');
  }

  function frame(now) {
    if(!game.open) return;
    const dt=lastFrame?Math.min(.05,(now-lastFrame)/1000):0;
    lastFrame=now;
    if (mode!=='paused') {
      time+=dt;elapsed+=dt;stagger=Math.max(0,stagger-dt);
      if(mode==='radio' && elapsed>=1.65) beginWave();
      if(mode==='aim') aim=1-Math.abs((elapsed*1.03)%2-1);
      if(mode==='wave') {
        const steps=Math.ceil(dt/.012);
        for(let i=0;i<steps&&mode==='wave';i++) stepWave(dt/steps);
      }
      if (lastArt<0 || (motion && time-lastArt>=1/30)) {
        const pose=mode==='friend'?'sleep':mode==='clear'?'defeat':
          mode==='wave'||mode==='radio'?'attack':'idle';
        drawGuardian(portrait,motion?time:0,pose,phase(),motion?stagger*2:0,calm/3);
        lastArt=time;
      }
      drawArena();
    }
    animation=requestAnimationFrame(frame);
  }

  const movement={ArrowUp:'up',KeyW:'up',ArrowLeft:'left',KeyA:'left',
                  ArrowDown:'down',KeyS:'down',ArrowRight:'right',KeyD:'right'};
  // 切换回合会替换指令按钮，按键松开时焦点可能已离开旧按钮。
  document.addEventListener('keydown',e=>{
    if(!game.open || e.ctrlKey || e.metaKey || e.altKey || e.isComposing) return;
    const dir=movement[e.code];
    const confirm=['Space','Enter','KeyZ'].includes(e.code);
    if (!(dir || confirm || e.code==='KeyP')) return;
    if (confirm && e.target.closest('.game-bar button') && e.code!=='KeyZ' &&
        e.target.matches(':focus-visible') && e.code==='Enter') return;
    e.preventDefault();
    if (dir && mode==='wave') { steer=null;held.add(dir);return; }
    if (e.repeat) return;
    if (e.code==='KeyP') {pause();return;}
    if (dir && commands.length>1) {
      const delta=dir==='left'||dir==='up'?-1:1;
      let n=selection;
      do { n=(n+delta+commands.length)%commands.length; } while(commands[n].button.disabled);
      select(n);commands[n].button.focus({preventScroll:true});
      beep(610,450,.046,'triangle');
    } else if(confirm) {
      const item=commands[selection];
      if (item && !item.button.disabled) item.run();
    }
  });
  document.addEventListener('keyup',e=>held.delete(movement[e.code]));
  function aimPointer(e) {
    const r=arena.getBoundingClientRect();
    steer={id:e.pointerId,x:(e.clientX-r.left)/r.width*W,y:(e.clientY-r.top)/r.height*H};
  }
  arena.addEventListener('pointerdown',e=>{
    if(e.button!==0) return;
    if(mode==='aim') {strike();return;}
    if(mode!=='wave') return;
    e.preventDefault();
    arena.setPointerCapture(e.pointerId);
    aimPointer(e);
  });
  arena.addEventListener('pointermove',e=>{
    if(steer?.id===e.pointerId) aimPointer(e);
  });
  arena.addEventListener('lostpointercapture',e=>{
    if(steer?.id===e.pointerId) steer=null;
  });
  $('#sound').onclick=()=>{
    sound=!sound;
    $('#sound').setAttribute('aria-pressed',String(sound));
    if(sound) beep(420,760);
  };
  $('#pause').onclick=pause;
  function loseFocus() {
    held.clear();steer=null;
    if(game.open && live()) pause();
  }
  window.addEventListener('blur',loseFocus);
  document.addEventListener('visibilitychange',()=>{ if(document.hidden) loseFocus(); });
  game.addEventListener('cancel',e=>{
    if(live()) { e.preventDefault();pause(); }
  });
  game.addEventListener('close',()=>{
    cancelAnimationFrame(animation);held.clear();steer=null;previous=null;
    if (audio?.state==='running') audio.suspend().catch(()=>{});
  });
  window.playHarbour=()=>{
    if(game.open) return;
    previous=null;lastFrame=0;
    reset();
    game.showModal();
    commands[0].button.focus({preventScroll:true});
    animation=requestAnimationFrame(frame);
  };
})();
)JS";
}
}  // namespace ssg
