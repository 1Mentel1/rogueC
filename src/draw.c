#include <rogue.h>

char msg[64] = "";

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
  if(entity->visible){
    mvaddch(entity->pos.y, entity->pos.x, entity->ch | entity->color);
  } else if (entity->seen){
    mvaddch(entity->pos.y, entity->pos.x, entity->ch | COLOR_PAIR(SEEN_ENTITY));
  }
}

void drawPlayer(void){
  mvaddch(player->entity->pos.y, player->entity->pos.x, player->entity->ch | player->entity->color);
}

void drawEverything(void)
{
  clear();
  drawMap();
  
  for(int i=0; i<sizeof(entityBuffer) / sizeof(Entity*);i++){
    if(entityBuffer[i] != NULL){
      drawEntity(entityBuffer[i]);
    }
  }

  drawPlayer();
  drawHud();
  mvprintw(MAP_HEIGHT+1, 1, msg);
}

void drawHud(void){
  int r = 1;
  mvprintw(r, MAP_WIDTH+1, "LEVEL: %d",player->stats.level); r+=1;
  mvprintw(r, MAP_WIDTH+1, "HP: %d/%d",player->stats.hp,player->stats.maxHp); r+=1;
  mvprintw(r, MAP_WIDTH+1, "ATK: %d",player->stats.attack); r+=1;
  mvprintw(r, MAP_WIDTH+1, "DEF: %d",player->stats.defence); r+=1;
  mvprintw(r, MAP_WIDTH+1, "GOLD: %d",player->stats.gold); r+=1;
  mvprintw(r, MAP_WIDTH+1, "XP: %d/%d",player->stats.xp,xpReq[player->stats.level-1]); r+=1;
  r+=1;
  mvprintw(r, MAP_WIDTH+1, "Player sees:"); r+=1;
  for(int j=0; j<sizeof(closestEnt) / sizeof(Entity*);j++){
    if(closestEnt[j] != NULL){
      mvaddch(r, MAP_WIDTH+1, closestEnt[j]->ch | closestEnt[j]->color);
      mvprintw(r, MAP_WIDTH+3, "%s",  closestEnt[j]->name);
      r+=1;
    }
  }
}

void printMessage(char newMsg[])
{
  strcpy(msg, newMsg);
}