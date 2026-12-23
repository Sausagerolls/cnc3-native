#include "game.h"
#include <string.h>
#include <strings.h>
static const Game games[] = {
  {"cnc3ep1.dat", "1.2", "CNC3EP1", "Command & Conquer 3 Kane's Wrath", 0xc06170, 0xc0d234, 0xbeacb0, 0xc09af0, 0x13c, 0xa2c5b0, 0x49a2e9, 0x4f309a, 0x4eb3bb},
  {"cnc3game.dat", "1.9", "CNC3", "Command & Conquer 3 Tiberium Wars", 0xc09158, 0xc11158, 0xbedd20, 0xc0ca7c, 0x130, 0xa4739c, 0x497a1b, 0x4f1aeb, 0x4ea506},
};
const Game *game = games;
int game_choose(const char *path) {
  const char *name = strrchr(path, '/'); if (!name) return 0; const char *dir = name; while (dir > path && dir[-1] != '/') dir--;
  for (unsigned i = 0; i < sizeof games / sizeof *games; i++) { size_t n = strlen(games[i].version); if (!strcasecmp(name + 1, games[i].program) && (size_t)(name - dir) == n && !strncmp(dir, games[i].version, n)) { game = &games[i]; return 1; } }
  return 0;
}
