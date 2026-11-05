#include <rogue.h>

const int MAP_HEIGHT = 25;
const int MAP_WIDTH = 100;


Player* player;
int xpReq[] = {10,15,25,40,65};
Tile** map;
Entity* entityBuffer[64] = {NULL};

int main(void)
{
  setup();
  
  gameLoop();

  exitGame();

  return 0;
}