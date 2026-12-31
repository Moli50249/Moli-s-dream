#pragma once

namespace ssg {
inline constexpr char kHarbour[] = R"JS(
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
)JS";
} // namespace ssg
