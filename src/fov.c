#include <rogue.h>

Entity* closestEnt[8] = {NULL};
int highestDist = 0;
int RADIUS = 10;

void add_to_list(Entity* entity, Entity* player){
  int len = sizeof(closestEnt) / sizeof(Entity*);
  int i = 0;
  while(i < len){
    if(closestEnt[i] != NULL){
      if(getManhDistance(player->pos, entity->pos) < getManhDistance(player->pos, closestEnt[i]->pos)){
        for(unsigned int j = len ; j-- > i ;){
          closestEnt[j] = closestEnt[j-1];
        }
        closestEnt[i] = entity;
        if(closestEnt[len-1] != NULL && highestDist < getManhDistance(player->pos, closestEnt[len-1]->pos)){
          highestDist = getManhDistance(player->pos, closestEnt[len-1]->pos);
        }
        break;
      }
    } else {
      closestEnt[i] = entity;
      break;
    }
    i++;
  }
}

void makeEntFOV(Entity* player){
  highestDist = 0;
  for(int i=0; i<sizeof(closestEnt) / sizeof(Entity*);i++){
    closestEnt[i] = NULL;
  }
  int seenEnt = 0;
  for(int i=0; i<sizeof(entityBuffer) / sizeof(Entity*);i++){
    if(entityBuffer[i] != NULL 
      && isInMap(entityBuffer[i]->pos.y, entityBuffer[i]->pos.x) 
      && isInCircle(entityBuffer[i]->pos.y,entityBuffer[i]->pos.x,player->pos.y,player->pos.x,RADIUS) 
      && lineOfSight(player->pos, entityBuffer[i]->pos)
    )
    {
      entityBuffer[i]->visible = TRUE;
      entityBuffer[i]->seen = TRUE;
      int dist = getManhDistance(player->pos,entityBuffer[i]->pos);
      if(seenEnt < sizeof(closestEnt) / sizeof(Entity*)){
        if(dist > highestDist){
          highestDist = dist;
        }
        add_to_list(entityBuffer[i],player);
      } else {
        if(dist < highestDist){
          add_to_list(entityBuffer[i],player);
        }
      }
      seenEnt+=1;
    }
  }
}

void makeFOV(Entity* player)
{ 
  int y, x, distance;
  
  Position target;

  map[player->pos.y][player->pos.x].visible = TRUE;
  map[player->pos.y][player->pos.x].seen = TRUE;

  for (y = player->pos.y - RADIUS; y < player->pos.y + RADIUS; y++)
  { 
    for (x = player->pos.x - RADIUS; x < player->pos.x + RADIUS; x++)
    { 
      target.y = y;
      target.x = x;
      distance = getDistance(player->pos, target);

      if (distance < RADIUS)
      { 
        if (isInMap(y, x) && lineOfSight(player->pos, target))
        { 
          map[y][x].visible = TRUE;
          map[y][x].seen = TRUE;
        } 
      } 
    } 
  }
  makeEntFOV(player);
}

void clearFOV(Entity* player)
{ 
  int y, x;

  for (y = player->pos.y - RADIUS; y < player->pos.y + RADIUS; y++)
  { 
    for (x = player->pos.x - RADIUS; x < player->pos.x + RADIUS; x++)
    {
      if (isInMap(y, x))
        map[y][x].visible = FALSE;
    }
  }
  
  for(int i=0; i<sizeof(entityBuffer) / sizeof(Entity*);i++){
    if(entityBuffer[i] != NULL){
      entityBuffer[i]->visible = FALSE;
    }
  }
}

bool lineOfSight(Position origin, Position target)
{
  if (origin.x == target.x && origin.y == target.y){return TRUE;}
  int t, x, y, abs_delta_x, abs_delta_y, sign_x, sign_y;

  abs_delta_x = abs(origin.x - target.x);
  abs_delta_y = abs(origin.y - target.y);

  sign_x = getSign(origin.x - target.x);
  sign_y = getSign(origin.y - target.y);

  x = target.x;
  y = target.y;

  if (abs_delta_x > abs_delta_y)
  {
    t = abs_delta_y * 2 - abs_delta_x;

    do
    {
      if (t >= 0)
      {
        y += sign_y;
        t -= abs_delta_x * 2;
      }

      x += sign_x;
      t += abs_delta_y * 2;

      if (x == origin.x && y == origin.y)
      {
        return TRUE;
      }
    }
    while (map[y][x].transparent);

    return FALSE;
  }
  else
  {
    t = abs_delta_x * 2 - abs_delta_y;

    do
    {
      if (t >= 0)
      {
        x += sign_x;
        t -= abs_delta_y * 2;
      }

      y += sign_y;
      t += abs_delta_x * 2;

      if (x == origin.x && y == origin.y)
      {
        return TRUE;
      }
    }
    while (map[y][x].transparent);

    return FALSE;
  }
}