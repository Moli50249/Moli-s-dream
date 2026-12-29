/* 由 src/web_battle.cpp 和 src/boss_art.hpp 生成 */
(() => {
  'use strict';

// 潮汐守卫。独立的 360 × 123 像素舞台，时间单位为秒。
function drawGuardian(ctx, time, pose, phase, hurt, calm) {
  ctx.save();
  ctx.imageSmoothingEnabled = false;
  const t = time, attack = pose === 'attack', sleep = pose === 'sleep', down = pose === 'defeat';
  const hot = phase === 2 && !sleep && !down;
  const sin = Math.sin, round = Math.round;
  const wave = (speed, offset = 0) => (1 + sin(t * speed + offset)) / 2;
  const charge = attack ? wave(6) : 0;
  const ink = '#16132e', night = '#282043', steel = '#50517e', edge = '#9595c4';
  const pearl = '#fff2d5', shell = '#ffcfac', shadow = '#c88284';
  const ember = hot ? '#ff4058' : '#ff843b', gold = hot ? '#ff9e65' : '#ffd469';
  const lamp = calm > .6 || sleep ? '#82ffe6' : gold;
  let brush = ctx;
  function r(x, y, w, h, colour) {
    brush.fillStyle = colour;
    brush.fillRect(round(x), round(y), w, h);
  }
  // 每个台阶 2 像素。用切角矩形搭出有厚度的金属零件。
  function plate(x, y, w, h, bevel, colour) {
    r(x, y + bevel, w, h - 2 * bevel, colour);
    for (let i = 0; i < bevel; i += 2) {
      const d = bevel - i;
      r(x + d, y + i, w - d * 2, 2, colour);
      r(x + d, y + h - i - 2, w - d * 2, 2, colour);
    }
  }
  function glint(x, y, s, colour) {
    r(x - s, y, 2*s+1, 1, colour);
    r(x, y - s, 1, 2*s+1, colour);
  }
  function sides(fn) {
    ctx.save();
    fn(1);
    ctx.scale(-1, 1);
    fn(-1);
    ctx.restore();
  }

  // 远景只绘制一次。局部伪随机序列保证每一局的海岸线和窗口完全一致。
  let seed = 239;
  const roll = n => Math.floor(((seed = seed * 16807 % 2147483647) / 2147483647) * n);
  if (!drawGuardian.harbour) {
    const bg = document.createElement('canvas');
    bg.width = 360;
    bg.height = 123;
    brush = bg.getContext('2d');
    const sky = ['#231e51','#2d255f','#372d73','#443684','#553988','#764590',
                 '#9e508e','#c86189','#e67c82','#ff9974','#ffbb83','#ffd38e'];
    sky.forEach((c, i) => r(0, i * 7, 360, 7, c));
    for (let i = 0; i < 134; ++i) {
      r(roll(360), roll(57), 1, 1, ['#ae93da','#9c8cc4','#ffdfbd'][roll(3)]);
    }
    // 低悬的月亮与横跨光晕的薄云。
    for (const [radius, colour] of [[36,'#ffbb8610'],[28,'#ffb27520'],[23,'#ffb87540'],[18,'#ffecaa']]) {
      for (let y = -radius; y <= radius; y++) {
        const dx = round(Math.sqrt(radius*radius - y*y));
        r(68-dx, 48+y, dx*2+1, 1, colour);
      }
    }
    for (let i = 0; i < 36; i++) {
      const x = roll(375) - 25, y = 25 + roll(44), w = 8 + roll(38);
      const c = y < 43 ? '#d578a27a' : '#ffc393b0';
      r(x, y, w, 1, c);
      r(x + 4, y-1, w-7, 1, c);
      if (w > 22) r(x+12, y-3, w-19, 2, c);
    }
    for (const [x,y,w] of [[37,50,22],[78,43,19],[57,55,34],[51,58,48],[46,62,38]]) {
      r(x, y, w, 1, '#ffab80');
    }
    for (let x = 0; x < 360; x += 3) {
      r(x, 68 + 4*sin(x/12) + 2*sin(x/5), 3, 12, '#c96a89');
      r(x, 74 + 3*sin(x/9), 3, 10, '#904f88');
    }
    // 海面和两岸城市。
    ['#e58785','#b76187','#8e5287','#6f4888','#533c7a','#3b326a','#292653','#1f1d43']
      .forEach((c,i) => r(0, 82 + 5*i, 360, 6, c));
    for (let i = 0; i < 180; i++) {
      const x = roll(360), y = 84 + roll(39);
      r(x, y, 2 + roll(13), 1, roll(2) ? '#a887e64f' : '#43275850');
    }
    for (let level = 0; level < 2; level++) {
      const tint = level ? '#362b63' : '#664184';
      for (let x = 0; x < 360;) {
        const w = 4 + roll(8);
        const coast = Math.min(x, 360-x);
        if (coast < (level ? 46 : 119) || (x > 81 && x < 118)) {
          const h = 3 + roll(coast < 42 ? 26 : 12);
          const y = 85 + 3*level - h;
          r(x, y, w, h, tint);
          r(x+1, y-2, w-3, 2, tint);
          if (!roll(3)) r(x+2, y-7, 1, 6, tint);
          for (let a = 2; a < w-1; a += 3) {
            for (let b = 2; b < h-1; b += 4) {
              if (roll(3)) r(x+a, y+b, 1, 2, roll(3) ? '#ffc47d' : '#df8bad');
            }
          }
        }
        x += w + 1;
      }
    }
    // 防波堤、航标灯塔。
    for (let x = 264; x < 360; x += 4) {
      const y = 89 - Math.min(17, (x-264)*.42) + roll(4);
      r(x, y, 4, 94-round(y), '#2b2451');
    }
    for (let y = 0; y < 27; y++) {
      const w = 4 + Math.floor(y / 8);
      r(305-w, 48+y, 2*w+1, 1, '#483067');
      r(306-w, 48+y, w, 1, y % 12 < 6 ? '#ffc695' : '#bb5768');
    }
    r(298, 46, 15, 3, '#292047');
    r(300, 39, 11, 7, '#33214e');
    r(301, 40, 8, 5, '#ffa457');
    r(303, 40, 4, 5, '#fffcc1');
    r(298, 38, 15, 2, '#30214c');
    r(300, 36, 11, 2, '#30214c');
    r(303, 34, 5, 2, '#30214c');
    r(305, 30, 1, 4, '#30214c');
    for (let x = 0; x < 360; x += 4) {
      if (x > 51 && x < 292) continue;
      const y = 94 + 2*sin(x/8) + roll(3);
      r(x, y-6, 4, 7, '#1c1b3c');
      if (!roll(3)) r(x, y-7, 3, 1, '#ffb25a');
    }
    drawGuardian.harbour = bg;
    brush = ctx;
  }
  seed = 2357;
  ctx.drawImage(drawGuardian.harbour, 0, 0);
  if (hot) r(0, 0, 360, 123, '#ff39421f');
  for (const [x,y] of [[16,12],[41,25],[105,8],[120,33],[233,12],[266,31],[284,8],[341,22]]) {
    glint(x, y, wave(2.6, x) > .76 ? 2 : 1, wave(2.6, x) > .4 ? '#ffe8b4' : '#bda6e9');
  }
  // 光束和潮水缓慢扫动，不随帧率变化。
  for (let i = 1; i < 23; ++i) {
    const h = 1 + Math.floor(i/4);
    r(301-i*4, 42 - h + i*sin(t*.65)*.6, 4, h*2+1, '#ffdc851f');
  }
  glint(305, 42, 2 + round(wave(3)), '#fff9b4');
  for (let i = 0; i < 78; ++i) {
    const depth = roll(37), x = i % 4 === 0 ? 300 : 68;
    const colour = depth < 16 ? '#ffda8a' : '#f49692';
    r(x+roll(15+depth)-7-depth/2+sin(t*1.7+i)*3, 85+depth, 1+round(6*wave(2.8,i)), 1, colour);
  }
  for (let i = 0; i < 3; ++i) {
    const x = 180 - 26 + i * 3, y = 114 + i*3;
    r(x, y, 52 - i*6, 2, '#18143088');
    r(x+10+sin(t*3+i)*5, y, 26-i*3, 1, i === 0 ? ember : '#ff898c');
  }

  // 机械猫各部件相对中心绘制，浮动、受击、落地共用变换。
  ctx.save();
  ctx.translate(180+round(hurt*3*sin(t*57)), (down ? 18 : sleep ? 14 : 7) +
    round((sleep || down ? 1 : 3)*sin(t*2.6) - charge*3));
  const armour = hurt > .15 ? '#fffdf3' : pearl;
  const aura = sleep ? '#66ffe0' : ember;
  const blink = (t % 4.1) < .12 && !attack;
  // 尾部电缆及浮动信标。
  const tail = round(sin(t*3)*3);
  for (let i = 0; i < 14; ++i) {
    const u = i / 13;
    const x = 18 + round(50 * sin(u*1.75));
    const y = 72 - round(40*u*u) + round(tail*u);
    r(x-6, y-5, 12, 11, ink);
    r(x-4, y-3, 8, 7, i%3 ? steel : shell);
  }
  plate(60, 20+tail, 16, 17, 4, ink);
  plate(62, 22+tail, 12, 12, 4, ember);
  r(65, 24+tail, 6, 8, lamp);
  r(66, 25+tail, 2, 4, '#fffbe6');
  glint(68, 16+tail, 2, '#fff6cf');

  // 悬浮引擎、胸甲和肩关节。
  sides(() => {
    const jet = 3 + round(3*wave(13));
    r(11, 89, 9, 7, ink);
    if (!down) {
      r(13, 94, 5, jet, aura);
      r(14, 94, 3, jet+2, lamp);
    }
    plate(18, 55, 28, 21, 6, ink);
    plate(20, 57, 24, 17, 4, steel);
    r(30, 59, 4, 12, edge);
    r(35, 59, 2, 14, ink);
  });
  plate(-29, 50, 58, 44, 12, ink);
  plate(-26, 51, 52, 40, 10, shadow);
  plate(-24, 51, 48, 37, 8, shell);
  plate(-21, 54, 42, 32, 8, armour);
  sides(() => {
    r(17, 73, 6, 2, steel);
    r(17, 77, 5, 2, steel);
    r(16, 81, 3, 2, steel);
  });
  // 暖色围巾与中央能量舱。
  r(-28, 58, 56, 9, ink);
  r(-25, 60, 50, 5, '#c4414e');
  r(-21, 61, 39, 2, ember);
  for (let pass = 0; pass < 2; pass++) {
    for (let i = 0; i < 9; ++i) {
      const y = 61 - i*2 + round(3*sin(t*4-i*.55));
      if (!pass) r(-29-i*5, y, 8, 10, ink);
      else r(-28-i*5, y+2, 6, 6, i === 7 ? gold : '#ea5351');
    }
  }
  plate(-16, 61, 32, 30, 8, ink);
  plate(-13, 63, 26, 25, 6, steel);
  plate(-11, 65, 22, 21, 6, down ? night : aura);
  if (!down) {
    plate(-8, 67, 16, 16, 4, lamp);
    const s = 3+round(2*wave(attack ? 10 : 4));
    glint(0, 74, s+1, '#fffde6');
    r(-2, 72, 5, 5, '#fffde6');
  }

  // 头顶航标灯，橙色相间的塔身与对岸灯塔呼应。
  r(-9, 2, 18, 15, ink);
  r(-11, 2, 22, 3, ink);
  r(-6, 0, 12, 2, ink);
  r(-6, 5, 12, 7, down ? steel : aura);
  r(-3+sin(t*3)*2, 5, 5, 7, down ? steel : lamp);
  if (!down) {
    const width = round(6+wave(3)*13+charge*15);
    sides(() => {
      r(8, 7, width, 2, '#ffe28778');
      r(9, 8, round(width*.6), 1, '#ffe3ad');
    });
  }
  // 耳壳与内衬。
  sides(() => {
    for (let i = 0; i < 15; ++i) {
      const x = 29 - i*2, w = 7 + i*2;
      r(x, 3 + i*2, w, 2, ink);
      if (i > 0) r(x+2, 3+i*2, w-5, 2, armour);
      if (i > 3) r(x+7, 3+i*2, w-12, 2, shadow);
      if (i > 5) r(x+9, 3+i*2, w-16, 2, ember);
    }
    r(34, 18, 4, 18, ink);
    r(33, 20, 2, 13, shell);
  });
  plate(-39, 13, 78, 50, 12, ink);
  plate(-36, 15, 72, 46, 10, shadow);
  plate(-36, 15, 72, 42, 10, shell);
  plate(-34, 15, 68, 38, 8, armour);
  // 侧面螺栓与沿海信号标识。
  sides(() => {
    plate(33, 29, 11, 21, 4, ink);
    r(36, 33, 5, 13, steel);
    r(37, 35, 3, 6, lamp);
    r(10, 16, 4, 4, shadow);
    r(15, 16, 3, 3, shadow);
    r(30, 48, 9, 3, ink);
    r(32, 54, 9, 2, ink);
  });
  plate(-32, 22, 64, 36, 10, ink);
  plate(-29, 24, 58, 30, 8, night);
  r(-20, 24, 40, 2, steel);
  r(-23, 26, 7, 2, steel);
  r(-7, 15, 14, 4, ember);
  r(-5, 19, 10, 2, ember);
  r(-3, 21, 6, 2, ember);
  // 眼神先于弹幕改变，平静后变成弯月眼。
  sides(() => {
    if (sleep || down || blink) {
      r(9, 40, 10, 2, down ? edge : lamp);
      r(11, 42, 6, 1, down ? steel : lamp);
    } else if (calm > .65 && !attack) {
      r(9, 37, 10, 2, lamp);
      r(8, 39, 3, 3, lamp);
      r(17, 39, 3, 3, lamp);
    } else {
      const eye = attack || hot ? gold : '#78fff0';
      plate(8, 31, 13, 14, 4, hot ? '#a9365e' : '#3c6587');
      plate(10, 32, 9, 12, 2, eye);
      r(12, 33, 4, 4, '#ffffed');
      r(13, 41, 5, 2, attack || hot ? ember : '#14b7c0');
      if (attack || hot) {
        for (let i = 0; i < 4; i++) {
          r(6+i*4, 28-i, 4, 9-i, night);
          r(6+i*4, 35-i*2, 4, 2, ember);
        }
      }
    }
    r(18, 46, 6, 2, calm > .25 ? '#ff9f93' : '#b76188');
    r(26, 43, 8, 2, shell);
    r(31, 42, 8, 2, shell);
    r(27, 47, 9, 2, shell);
    r(33, 49, 7, 2, shell);
    r(2, 48, 4, 2, shell);
    r(6, 46, 2, 2, shell);
    r(0, 46, 2, 2, shell);
  });
  r(-3, 42, 6, 2, '#ffac93');
  r(-1, 44, 2, 2, '#ffac93');

  // 两个独立悬浮的机械爪，攻击时打开炮口并吸入光点。
  sides(sign => {
    ctx.save();
    ctx.translate(50 + round(6*charge), 72 + round(3*sin(t*3+sign)) - round(15*charge));
    plate(-16, -16, 32, 32, 8, ink);
    plate(-14, -14, 28, 27, 6, shadow);
    plate(-13, -14, 26, 24, 6, armour);
    r(-7, -12, 14, 3, shell);
    r(-5, -11, 10, 2, steel);
    plate(-9, -8, 18, 18, 4, ink);
    plate(-7, -6, 14, 14, 4, steel);
    plate(-5, -4, 10, 10, 2, down ? night : aura);
    if (!down) r(-3, -2, 6, 6, lamp);
    for (let i = -1; i <= 1; i++) {
      const x = i*(8+round(charge*3)), y = 10 - Math.abs(i)*2;
      plate(x-5, y, 10, 11, 2, ink);
      r(x-3, y+2, 6, 5, shell);
      r(x-3, y+2, 6, 3, armour);
      r(x-1, y+7, 3, 3, edge);
    }
    if (attack) {
      const size = 2 + round(5*charge);
      glint(0, 1, size+2, '#fffad0');
      r(-size, 0, size*2, 3, '#fffad0');
      for (let i = 0; i < 7; ++i) {
        const d = 25 - ((i*4+t*36)%25), a = i*2.4+t;
        r(d*sin(a), d*Math.cos(a), 2, 2, gold);
      }
    }
    ctx.restore();
  });
  if (hurt > 0) {
    for (let i = 0; i < 9; ++i) {
      const a = i * 2.4, d = 35 + round(28*(1-hurt));
      glint(round(d*sin(a)), 45+round(.67*d*Math.cos(a)), 1+round(hurt*2), pearl);
    }
  }
  ctx.restore();
  ctx.restore();
}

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
