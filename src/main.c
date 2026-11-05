#include <rogue.h>

const int MAP_HEIGHT = 25;
const int MAP_WIDTH = 100;


Player* player;
Tile** map;
Entity* enemyBuffer[64];

int main(void)
{
  setup();

  printMessage("Text");
  
  gameLoop();

  exitGame();

  return 0;
}