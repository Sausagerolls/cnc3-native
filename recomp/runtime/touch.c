// Moves the game's camera directly, and enlarges its battle panels when they are drawn.
#include "host.h"
#include "game.h"
#include "touch.h"
#include <math.h>
#include <pthread.h>
#include <string.h>
enum { TARGET = 0x0c, TURN = 0x28, HEIGHT = 0x40, VIEW_ROWS = 0x2a80, SIZE = 0x18, FIELD = 0x6c, UP_TO_DATE = 0x240c }; // in the camera object: look-at point, angle, wanted height, view matrix, screen size, angle of view across the screen, flag that the matrix fits the rest
enum { LEFT_ORDERS = 0x8c }; // in the settings object: the option AlternateMouseSetup
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; static float pans[64][4], zoom_ = 1, turn_; static int npan;
static unsigned word(unsigned a) { unsigned v; memcpy(&v, G + a, 4); return v; }
int touch_battle(void) { unsigned logic; return G && G[game->match] == 1 && word(game->camera) && (logic = word(game->logic)) && !G[logic + game->paused]; }
int touch_menu_side(int w, int h) { int side = (w - h * 16 / 9) / 2; return G && !G[game->match] && side > 4 ? side : 0; }
void touch_pan(float x0, float y0, float x1, float y1) {
  pthread_mutex_lock(&lock); if (npan == 64) npan = 0; float *p = pans[npan++]; p[0] = x0; p[1] = y0; p[2] = x1; p[3] = y1; pthread_mutex_unlock(&lock);
}
void touch_zoom(float f) { pthread_mutex_lock(&lock); zoom_ *= f; pthread_mutex_unlock(&lock); }
void touch_turn(float r) { pthread_mutex_lock(&lock); turn_ += r; pthread_mutex_unlock(&lock); }
// The ground point under a pixel, relative to the camera, on the level of the look-at point.
static float view[2]; // width and height factors of the projection
static int ground(const float *m, float drop, const unsigned *size, float x, float y, float *out) {
  float a = (2 * x / size[0] - 1) / view[0], b = (1 - 2 * y / size[1]) / view[1], d[3]; for (int i = 0; i < 3; i++) d[i] = m[i] * a + m[4 + i] * b - m[8 + i];
  if (d[2] > -.15f) d[2] = -.15f; // near the horizon the ground would run away
  out[0] = d[0] * drop / -d[2]; out[1] = d[1] * drop / -d[2]; return 1;
}
void touch_apply(Cpu *cpu) { // on the game's thread, once a frame
  if (panels_scale && touch_battle()) G[word(game->settings) + LEFT_ORDERS] = 1; // a tap gives orders, a right click deselects; the player's saved option is not changed
  pthread_mutex_lock(&lock); float p[64][4], z = zoom_, t = turn_; int n = npan; memcpy(p, pans, sizeof p); npan = 0; zoom_ = 1; turn_ = 0; pthread_mutex_unlock(&lock);
  if ((!n && z == 1 && t == 0) || !touch_battle()) return;
  unsigned char *c = G + word(game->camera); float at[3], m[12]; unsigned size[2]; memcpy(at, c + TARGET, 12); memcpy(m, c + VIEW_ROWS, 48); memcpy(size, c + SIZE, 8); if (!size[0] || !size[1]) return;
  float field; memcpy(&field, c + FIELD, 4); if (!(field > .1f && field < 3)) return; view[0] = 1 / tanf(field / 2); view[1] = view[0] * size[0] / size[1];
  float eye = -(m[2] * m[3] + m[6] * m[7] + m[10] * m[11]), drop = eye - at[2]; if (!(drop > 10)) return;
  for (int i = 0; i < n; i++) { float a[2], b[2]; ground(m, drop, size, p[i][0], p[i][1], a); ground(m, drop, size, p[i][2], p[i][3], b); at[0] += a[0] - b[0]; at[1] += a[1] - b[1]; }
  if (n) memcpy(c + TARGET, at, 8); // the game keeps the camera inside the map
  if (z != 1) { float h; memcpy(&h, c + HEIGHT, 4); h /= z; h = h < 180 ? 180 : h > 600 ? 600 : h; memcpy(c + HEIGHT, &h, 4); }
  if (t != 0) { float r; memcpy(&r, c + TURN, 4); r = remainderf(r + t, 2 * (float)M_PI); memcpy(c + TURN, &r, 4); }
  // as the game's own setters do: clear the flag, then work out the view again (this = the camera)
  c[UP_TO_DATE] = 0; u32 keep[3] = {cpu->r[0], cpu->r[1], cpu->r[2]}; Xmm x[8]; memcpy(x, cpu->x, sizeof x); cpu->r[1] = word(game->camera); call_guest(cpu, game->view, 0, 0); cpu->r[0] = keep[0]; cpu->r[1] = keep[1]; cpu->r[2] = keep[2]; memcpy(cpu->x, x, sizeof x);
}

// ---- the battle panels. The game draws them for a mouse: map, build buttons and the selected unit in one column along the
// right edge, and a bar of orders in the bottom left corner. Each panel is one part of the screen, 768 lines high; it is drawn
// again elsewhere at another size, and touches there are taken back.
enum { MAP, BUILD, UNIT, BAR, PANELS };
static struct { float r[4]; Place to; int seen, on; } part[PANELS]; static int W, H; float panels_scale; static float pointer[2];
static void put(int i, float x0, float y0, float x1, float y1, float s, float x, float y) { // the part's top left corner goes to x, y
  part[i].r[0] = x0; part[i].r[1] = y0; part[i].r[2] = x1; part[i].r[3] = y1; Place *p = &part[i].to; p->s = s; p->x = x - s * x0; p->y = y - s * y0;
  p->clip[0] = fmaxf(0, floorf(x)); p->clip[1] = fmaxf(0, floorf(y)); p->clip[2] = fminf(W, ceilf(x + s * (x1 - x0))); p->clip[3] = fminf(H, ceilf(y + s * (y1 - y0)));
}
void panels_setup(int w, int h, float finger, float left, float right, float top) {
  W = w; H = h; float u = h / 768.f, s = finger / (64 * u), edge = w - right, a0 = w - 250 * u, c0 = w - 232 * u;
  if (s > 1.1f) { // a small screen: the map goes to the top left, the other panels fill the right side below `top`
    float most = (h - top) / ((315 + 212) * u); s = s > most ? most : s; if (s < 1) s = 1; float cy = h - s * 212 * u, side = edge + s * 26 * u; if (side > w) side = w; // the frame's outer border may lie under a rounded corner
    put(MAP, a0, 0, w, 241 * u, 1.1f, left, 0); put(BUILD, a0, 241 * u, w, 556 * u, s, side - s * 250 * u, cy - s * 315 * u); put(UNIT, c0, 556 * u, w - 24 * u, h, s, side - s * 232 * u, cy); put(BAR, 0, 730 * u, 440 * u, h, 1.4f, left, h - 1.4f * 38 * u);
  } else { s = 1; put(MAP, a0, 0, w, 241 * u, 1, edge - 250 * u, 0); put(BUILD, a0, 241 * u, w, 556 * u, 1, edge - 250 * u, 241 * u); put(UNIT, c0, 556 * u, w - 24 * u, h, 1, edge - 232 * u, 556 * u); put(BAR, 0, 730 * u, 440 * u, h, 1, left, 730 * u); }
  panels_scale = s;
}
void panels_frame(void) { for (int i = 0; i < PANELS; i++) { part[i].on = part[i].seen; part[i].seen = 0; }
  // the row of build tabs belongs to the frame of the map; the buttons below it come and go
  Place *p = &part[BUILD].to; float *r = part[BUILD].r; r[3] = (part[BUILD].on ? 556 : 282) * H / 768.f; part[BUILD].on = part[MAP].on; p->clip[3] = fminf(H, ceilf(p->s * r[3] + p->y)); }
void panels_pointer(float x, float y) { pointer[0] = x; pointer[1] = y; }
// A panel counts as shown when its frame was drawn in the last picture.
static void notice(const float *b) {
  float u = H / 768.f, w = (b[2] - b[0]) / u, h = (b[3] - b[1]) / u, x = (W - b[0]) / u, y = b[1] / u;
  if (x > 240 && x < 256 && w > 240 && y < 5 && h > 250 && h < 310) part[MAP].seen = 1;
  if (x > 218 && x < 234 && w > 180 && y > 270 && y < 310 && h > 100) part[BUILD].seen = 1;
  if (x > 218 && x < 238 && w > 190 && y > 545 && y < 570 && h > 180) part[UNIT].seen = 1;
  if (b[0] < 6 && y > 720 && w > 400 && w < 460) part[BAR].seen = 1;
}
int panels_place(const float b[4], Place out[4]) {
  if (!panels_scale || b[2] <= b[0]) return 0; notice(b); int n = 0; float u = H / 768.f;
  if (b[2] - b[0] > W * .5f) return 0;
  for (int i = 0; i < PANELS; i++) { if (!part[i].on) continue; const float *r = part[i].r;
    int across = i == BAR ? b[2] <= r[2] + 4 : b[0] >= part[MAP].r[0] - 4;
    if (across && b[1] < r[3] && b[3] > r[1] && b[0] < r[2] && b[2] > r[0] && n < 4) out[n++] = part[i].to; }
  if (n) return n;
  // a description opens to the left of its panel: keep it beside the finger's panel and level with the finger
  for (int i = BUILD; i <= UNIT; i++) { const float *r = part[i].r; if (!part[i].on || pointer[0] < r[0] || pointer[0] >= r[2] || pointer[1] < r[1] || pointer[1] >= r[3]) continue;
    float x = W - 226 * u; if (b[2] > x + 6 * u || b[0] < x - 360 * u || fabsf(b[1] - pointer[1]) > 200 * u) continue;
    Place p = {1.25f, 0, 0, {0, 0, W, H}}; p.x = part[i].to.clip[0] - 6 - p.s * x; p.y = part[i].to.s * pointer[1] + part[i].to.y - p.s * pointer[1]; float low = H - 150 * u; if (part[i].to.s * pointer[1] + part[i].to.y > low) p.y = low - p.s * pointer[1]; out[0] = p; return 1; }
  return 0;
}
int panels_hit(float x, float y, float *gx, float *gy) {
  *gx = x; *gy = y; if (!panels_scale) return ON_MAP; float u = H / 768.f;
  for (int i = 0; i < PANELS; i++) if (part[i].on) { const Place *p = &part[i].to; if (x < p->clip[0] || x >= p->clip[2] || y < p->clip[1] || y >= p->clip[3]) continue;
    *gx = (x - p->x) / p->s; *gy = (y - p->y) / p->s; return i == MAP && *gx > W - 218 * u && *gx < W - 31 * u && *gy > 40 * u && *gy < 222 * u ? ON_MINIMAP : ON_PANEL; }
  for (int i = 0; i < PANELS; i++) if (part[i].on) { const float *r = part[i].r; if (x >= r[0] && x < r[2] && y >= r[1] && y < r[3]) return ON_NOTHING; } // the game still has the panel here
  return ON_MAP;
}
