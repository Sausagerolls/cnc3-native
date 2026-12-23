// The two games this project converts. They share an engine, but its data lies at other addresses in each.
#pragma once
typedef struct {
  const char *program, *version, *sku, *saves; // the program's file name, the supported version, start of the archive list's name, folder for saved games and options
  unsigned camera, settings;           // where the pointers to the camera and to the settings object are kept
  unsigned match;                      // the byte that is 1 from the start of a match to its end
  unsigned logic, paused;              // where the pointer to the game logic is kept; the byte in it that is 1 while a menu pauses the match
  unsigned resolution;                 // the text "%d%d" that the option "Resolution" is read with
  unsigned view;                       // the function that works out the camera's view
  unsigned focus_on, focus_off;        // where the calls return to that tell Windows about a control that gains or loses the focus
} Game;
extern const Game *game;
int game_choose(const char *path);     // by the path of the program, <game folder>/RetailExe/<version>/<program>; 0 if it is neither
