#include <rogue.h>

const int MAP_HEIGHT = 25;
const int MAP_WIDTH = 100;

int currentFloor = 1;
Player* player;
Tile** map;
Entity* entityBuffer[64] = {NULL};

int main(void)
{
  setup();
  
  gameLoop();

  exitGame();

  return 0;
}