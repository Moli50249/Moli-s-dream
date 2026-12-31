#pragma once

namespace ssg {
// 弧形灯串沿两个上角垂下，右侧复用镜像。
inline constexpr char kLanterns[] = R"NY(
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
)NY";
}  // namespace ssg
