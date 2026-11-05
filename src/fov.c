#include <rogue.h>

void makeFOV(Entity* player)
{ 
  int y, x, distance;
  int RADIUS = 15;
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
  for(int i=0; i<sizeof(entityBuffer) / sizeof(Entity*);i++){
    if(entityBuffer[i] != NULL 
      && isInMap(entityBuffer[i]->pos.y, entityBuffer[i]->pos.x) 
      && isInCircle(entityBuffer[i]->pos.y,entityBuffer[i]->pos.x,player->pos.y,player->pos.x,RADIUS) 
      && lineOfSight(player->pos, entityBuffer[i]->pos))
    {
      entityBuffer[i]->visible = TRUE;
      entityBuffer[i]->seen = TRUE;
    }
  }
}

void clearFOV(Entity* player)
{ 
  int y, x;
  int RADIUS = 15;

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