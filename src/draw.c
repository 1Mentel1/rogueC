#include <rogue.h>

char msg[3][128] = {"","",""};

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
  } else if (entity->seen && (map == NULL || map[entity->pos.y][entity->pos.x].seen)){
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
  //mvprintw(MAP_HEIGHT+1, 1, msg[0]);
  for(int i = 0; i < 3; i++){
    mvprintw(MAP_HEIGHT+1+i, 1, msg[i]);
  }
}

void drawHud(void){
  mvprintw(0, MAP_WIDTH+1, "= FLOOR %d =",currentFloor);
  int r = 2;
  mvprintw(r, MAP_WIDTH+1, "LEVEL: %d",player->pStats.level); r+=1;
  mvprintw(r, MAP_WIDTH+1, "HP: %d/%d",player->stats.hp,player->stats.maxHp); r+=1;
  mvprintw(r, MAP_WIDTH+1, "ATK: %d",player->stats.attack+player->pStats.attackBase); r+=1;
  mvprintw(r, MAP_WIDTH+1, "DEF: %d",player->stats.defence+player->pStats.defenceBase); r+=1;
  mvprintw(r, MAP_WIDTH+1, "GOLD: %d",player->pStats.gold); r+=1;
  mvprintw(r, MAP_WIDTH+1, "XP: %d/%d",player->pStats.xp,getLevelXp(player->pStats.level)); r+=1;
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

void printMessage(char newMsg[],int line)
{
  if(line < 0 || line >= sizeof(msg)/sizeof(msg[0])){return;}
  strcpy(msg[line], newMsg);
}