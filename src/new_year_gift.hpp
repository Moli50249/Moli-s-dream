#pragma once

namespace ssg {
// 盒底和盖子分层，小猫在两者之间升起。所有尺寸均使用同一个 SVG 坐标系。
inline constexpr char kGift[] = R"GIFT(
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
)GIFT";
}  // namespace ssg
