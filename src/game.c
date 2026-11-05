#include <rogue.h>

bool cursesSetup(void)
{ 
  initscr();
  noecho();
  curs_set(0);

  if (has_colors())
  {
    start_color();

    init_pair(VISIBLE_COLOR, COLOR_WHITE, COLOR_BLACK);
    init_pair(SEEN_COLOR, COLOR_CYAN, COLOR_BLACK);
    init_pair(PLAYER_COLOR, COLOR_YELLOW, COLOR_BLACK);
    init_pair(ENEMY_COLOR, COLOR_RED, COLOR_BLACK);
    return 1;
  } else {
    mvprintw(20, 50, "Your system doesn't support color. Can't start game!");
    getch();
    return 0;
  }
}

void setup(){
  Position start_pos;
  cursesSetup();
  srand(time(NULL));
  
  map = createMapTiles();
  start_pos = setupMap();
  player = createPlayer(start_pos);
}

void gameLoop(void)
{ 
  int ch;
  makeFOV(player->entity);
  drawEverything();

  while(ch = getch())
  { 
    if (ch == 'q') { break;} 

    handleInput(ch);
    drawEverything();
  } 
}

void exitGame(void)
{ 
  endwin();
  free(player);
  freeMap();
}