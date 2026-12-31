#pragma once

namespace ssg {
inline constexpr char kFireworks[] = R"JS(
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
)JS";
}  // namespace ssg
