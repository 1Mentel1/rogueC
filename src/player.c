#include <rogue.h>

int playerTarget = -1;

Player* createPlayer(Position start_pos)
{
  Player* newPlayer = calloc(1, sizeof(Player));
  Entity* newEntity = calloc(1, sizeof(Entity));
  //Player* newPlayer = calloc(1, sizeof(Player));
  newPlayer->entity = newEntity;
  newEntity->pos.y = start_pos.y;
  newEntity->pos.x = start_pos.x;
  newEntity->ch = '@';
  newEntity->color = COLOR_PAIR(PLAYER_COLOR);
  newEntity->parent = newPlayer;
  newEntity->type = Type_Player;
  
  newPlayer->stats.level = 1;
  newPlayer->stats.maxHp = 10;
  newPlayer->stats.attack = 0;
  newPlayer->stats.attackBase = 2;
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

void checkCollider(){
  playerTarget = -1;
  for(int i=0; i<sizeof(entityBuffer) / sizeof(Entity*);i++){
    if(entityBuffer[i] != NULL){
      if(entityBuffer[i]->pos.x==player->entity->pos.x && entityBuffer[i]->pos.y==player->entity->pos.y){
        if(playerTarget == -1 || entityBuffer[playerTarget]->type!=Type_Enemy){
          playerTarget = i;
        }
      }
    }
  }
  
  if(playerTarget==-1){
    printMessage("");
  } else {
    char str[64] = "You are standing on a ";
    printMessage(strcat(str,entityBuffer[playerTarget]->name));
  }
}