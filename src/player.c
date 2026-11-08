#include <rogue.h>

Player* createPlayer(Position start_pos)
{
  Player* newPlayer = calloc(1, sizeof(Player));
  Entity* newEntity = calloc(1, sizeof(Entity));
  //Player* newPlayer = calloc(1, sizeof(Player));
  newPlayer->entity = newEntity;
  newPlayer->entity->pos.y = start_pos.y;
  newPlayer->entity->pos.x = start_pos.x;
  newPlayer->entity->ch = '@';
  newPlayer->entity->color = COLOR_PAIR(PLAYER_COLOR);
  newPlayer->stats.level = 1;
  newPlayer->stats.maxHp = 10;
  newPlayer->stats.attack = 1;
  newPlayer->stats.defence = 0;
  newPlayer->stats.hp = 10;
  newPlayer->stats.gold = 0;
  newPlayer->stats.xp = 0;
  
  return newPlayer;
}

void handleInput(int input)
{
  Position newPos = { player->entity->pos.y, player->entity->pos.x };
  
  switch(input)
  {
    //up
    case 'w':
      newPos.y--;
      break;
    //down
    case 's':
      newPos.y++;
      break;
    //left
    case 'a':
      newPos.x--;
      break;
    //right
    case 'd':
      newPos.x++;
      break;
    default:
      break;
    
  }
  movePlayer(newPos);
}

void movePlayer(Position newPos)
{ 
  if (map[newPos.y][newPos.x].walkable)
  {
    clearFOV(player->entity);
    player->entity->pos.y = newPos.y;
    player->entity->pos.x = newPos.x;
    makeFOV(player->entity);
  }
}