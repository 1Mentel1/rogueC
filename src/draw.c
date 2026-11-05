#include <rogue.h>

char msg[1];

void drawMap(void)
{ 
  for (int y = 0; y < MAP_HEIGHT; y++)
  { 
    for (int x = 0; x < MAP_WIDTH; x++)
    { 
      if (map[y][x].visible)
      {
        mvaddch(y, x, map[y][x].ch | map[y][x].color);
      }
      else if (map[y][x].seen)
      {
        mvaddch(y, x, map[y][x].ch | COLOR_PAIR(SEEN_COLOR));
      }
      else
      {
        mvaddch(y, x, ' ');
      }
    } 
  } 
} 

void drawEntity(Entity* entity)
{ 
  mvaddch(entity->pos.y, entity->pos.x, entity->ch | entity->color);
} 

void drawEverything(void)
{
  clear();
  drawMap();
  drawEntity(player->entity);
  drawHud();
  //mvprintw(MAP_HEIGHT+3, 1, msg);
}

void drawHud(void){
  mvprintw(MAP_HEIGHT+3, 1, "Lvl: %d  HP: %d/%d  Gold: %d  XP: ",player->stats.level,player->stats.hp,player->stats.maxHp,player->stats.gold);
}

void printMessage(char newMsg[])
{
  strcpy(msg, newMsg);
}