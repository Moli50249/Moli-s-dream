#pragma once

namespace ssg {
inline constexpr const char* kBossArt = R"BOSSART(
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
)BOSSART";
}  // namespace ssg
