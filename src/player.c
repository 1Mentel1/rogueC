#include <rogue.h>

int playerTarget = -1;
int controlMode = 0;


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

bool handleInput(int input) //returns whether an input was interpreted
{
  Position newPos = { player->entity->pos.y, player->entity->pos.x };
  
  switch (controlMode)
  {
    case 0:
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
        case 'e':
          if(playerTarget != -1 && entityBuffer[playerTarget]->type==Type_Item){
            useItemFromBuffer(playerTarget);
          } else if (playerTarget != -1 && entityBuffer[playerTarget]->type==Type_Object){
            Object* obj = entityBuffer[playerTarget]->parent;
            objectAction(obj->actionId);
          }
          return TRUE;
          break;
        
        default:
          break;
      }
      break;
    
    case 1:
      switch(input)
      {
        case 'z':
          return TRUE;
          break;
        case 'x':
          if(randRange(1,10)==1){
            controlMode=0;
            char str[64] = "You have ran away from the ";
            printMessage(strcat(str,entityBuffer[playerTarget]->name));
          } else {
            char str[64] = "You have failed to run away from the ";
            printMessage(strcat(str,entityBuffer[playerTarget]->name));
          }
          return TRUE;
          break;
        default:
          break;
      }
      break;
    
    default:
      break;
  }
  
  if(player->entity->pos.y != newPos.y || player->entity->pos.x != newPos.x){
    movePlayer(newPos);
    return TRUE;
  } 
  return FALSE;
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
  bool changedTarget = TRUE;
  int prevTarget = playerTarget;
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
  if(playerTarget==prevTarget){
    changedTarget = FALSE;
  }

  if(playerTarget==-1){
    printMessage("");
  } else if(entityBuffer[playerTarget]->type==Type_Enemy) {
    if(changedTarget){
      controlMode=1;
      char str[64] = "You are being attacked by a ";
      printMessage(strcat(str,entityBuffer[playerTarget]->name));
    }
  } else {
    char str[64] = "You are standing on a ";
    printMessage(strcat(str,entityBuffer[playerTarget]->name));
  }
}
