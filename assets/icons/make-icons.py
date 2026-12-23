# Draws this project's app icons as SVG: original crystal art and the game's name. Run from the repository root, then
# convert each SVG to PNG (scripts do this with sips).
import math
def crystal(x, y, w, h, lean, c):   # a six-sided shard standing on (x, y), drawn as five faces
    t = (x + lean, y - h); s = h * .24; l = (x - w / 2 + lean * .76, y - h + s); r = (x + w / 2 + lean * .76, y - h + s * .9); m = (x + w * .08 + lean * .76, y - h + s * 1.35)
    bl = (x - w * .36, y); br = (x + w * .36, y); bm = (x + w * .06, y + w * .16)
    P = lambda *p: ' '.join(f'{a:.0f},{b:.0f}' for a, b in p)
    return (f'<polygon points="{P(t, l, bl, bm, br, r)}" fill="{c[1]}"/><polygon points="{P(l, m, bm, bl)}" fill="{c[0]}"/>'
            f'<polygon points="{P(m, r, br, bm)}" fill="{c[2]}"/><polygon points="{P(t, l, m)}" fill="{c[3]}"/><polygon points="{P(t, m, r)}" fill="{c[1]}"/>')
GREEN = ('#2fbf4a', '#7dff7a', '#0d6b2a', '#d6ffc4'); RED = ('#d3301c', '#ff7a45', '#6e0d0d', '#ffd9a8')
def cluster(c, cx=512, k=1, base=800):
    L = [(-215, 150, 300, -95), (225, 150, 340, 105), (-105, 170, 470, -45), (125, 165, 440, 50), (0, 215, 610, 0)]
    return ''.join(crystal(cx + x * k, base + (20 if abs(x) > 150 else 0) * k, w * k, h * k, l * k, c) for x, w, h, l in L)
def ground(c, cx=512, k=1, base=800): return f'<ellipse cx="{cx}" cy="{base + 20 * k}" rx="{370 * k}" ry="{58 * k}" fill="{c}"/>'
def hexes(c):
    o = ''
    for j in range(-1, 9):
        for i in range(-1, 8):
            x = i * 150 + (75 if j % 2 else 0); y = j * 130
            o += '<polygon points="' + ' '.join(f'{x + 80 * math.sin(a * math.pi / 3):.0f},{y + 80 * math.cos(a * math.pi / 3):.0f}' for a in range(6)) + '"/>'
    return f'<g fill="none" stroke="{c}" stroke-width="3" opacity=".35">{o}</g>'
halo = lambda c, i: f'<radialGradient id="{i}"><stop offset="0" stop-color="{c}" stop-opacity=".8"/><stop offset="1" stop-color="{c}" stop-opacity="0"/></radialGradient>'
def names(big, y=868, k=1, cx=512):  # the game's name in white, the series in gold, as on the Red Alert 3 icons
    f = 'font-family="Impact, Arial Black, sans-serif" text-anchor="middle"'
    return (f'<text x="{cx}" y="{y}" {f} font-size="{150 * k:.0f}" textLength="{830 * k:.0f}" lengthAdjust="spacingAndGlyphs" fill="#ffffff" stroke="#000" stroke-opacity=".35" stroke-width="{6 * k:.0f}" paint-order="stroke">{big}</text>'
            f'<text x="{cx}" y="{y + 100 * k:.0f}" {f} font-size="{78 * k:.0f}" textLength="{830 * k:.0f}" lengthAdjust="spacing" fill="#f5b938">COMMAND &amp; CONQUER 3</text>')
def page(a, b, body, extra=''):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024" width="1024" height="1024"><defs><radialGradient id="b" cx=".5" cy=".45" r=".75">'
            f'<stop offset="0" stop-color="{a}"/><stop offset="1" stop-color="{b}"/></radialGradient>{extra}</defs><rect width="1024" height="1024" fill="url(#b)"/>{body}</svg>')
clear = lambda body, extra='': f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024" width="1024" height="1024"><defs>{extra}</defs>{body}</svg>'
eclipse = lambda cy=330, r=230: f'<circle cx="512" cy="{cy}" r="{r * 1.55:.0f}" fill="url(#h)"/><circle cx="512" cy="{cy}" r="{r}" fill="#ff9a4a"/><circle cx="512" cy="{cy}" r="{r - 15}" fill="#1a0405"/>'
TIBERIUM, KANE = 'TIBERIUM WARS', 'KANE&#8217;S WRATH'
f = {
  'tiberium': page('#1c5a30', '#04140b', hexes('#4fd06a') + '<circle cx="512" cy="400" r="400" fill="url(#h)"/>' + ground('#062612', 512, .8, 650) + cluster(GREEN, 512, .8, 650) + names(TIBERIUM), halo('#59ff6a', 'h')),
  'kane': page('#5a1210', '#140303', hexes('#d04a3a') + eclipse() + ground('#1c0404', 512, .72, 660) + cluster(RED, 512, .72, 660) + names(KANE), halo('#ff6a2a', 'h')),
  'launcher': page('#2b3440', '#080b10', hexes('#7f93ab') + ground('#05070a', 340, .62, 640) + ground('#05070a', 690, .62, 640) + cluster(RED, 690, .62, 625) + cluster(GREEN, 335, .62, 650)
                   + '<text x="512" y="868" font-family="Impact, Arial Black, sans-serif" text-anchor="middle" font-size="150" textLength="830" lengthAdjust="spacingAndGlyphs" fill="#ffffff">C&amp;C 3</text>'
                   + '<text x="512" y="968" font-family="Impact, Arial Black, sans-serif" text-anchor="middle" font-size="78" textLength="830" lengthAdjust="spacing" fill="#f5b938">LAUNCHER</text>'),
  # Android shows the middle two thirds of a foreground; the name stays inside it
  'android-foreground-tiberium': clear(cluster(GREEN, 512, .5, 560) + names(TIBERIUM, 660, .62), ''),
  'android-foreground-kane': clear(eclipse(400, 140) + cluster(RED, 512, .45, 565) + names(KANE, 660, .62), halo('#ff6a2a', 'h')),
}
for n, s in f.items(): open(f'assets/icons/{n}.svg', 'w').write(s)
