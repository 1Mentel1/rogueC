#include <rogue.h>

int playerTarget = -1;
int controlMode = 0;
bool stopClear = FALSE;
int queuedLvls = 0;

Player *createPlayer(Position start_pos)
{
  Player *newPlayer = calloc(1, sizeof(Player));
  Entity *newEntity = calloc(1, sizeof(Entity));
  // Player* newPlayer = calloc(1, sizeof(Player));
  newPlayer->entity = newEntity;
  newEntity->pos.y = start_pos.y;
  newEntity->pos.x = start_pos.x;
  newEntity->ch = '@';
  newEntity->color = COLOR_PAIR(PLAYER_COLOR);
  newEntity->parent = newPlayer;
  newEntity->type = Type_Player;

  newPlayer->stats.maxHp = 15;
  newPlayer->stats.attack = 2;
  newPlayer->stats.defence = 0;
  newPlayer->stats.hp = 15;

  newPlayer->pStats.attackBase = 0;
  newPlayer->pStats.defenceBase = 0;
  newPlayer->pStats.level = 1;
  newPlayer->pStats.gold = 0;
  newPlayer->pStats.xp = 0;

  return newPlayer;
}

void controlsMessage(int id)
{
  switch (id)
  {
  case 0:
    printMessage("wasd: move | e: interact", 2);
    break;
  case 1:
    printMessage("z: attack | x: flee", 2);
    break;
  default:
    break;
  }
}

bool explorationControls(int input){
  Position newPos = {player->entity->pos.y, player->entity->pos.x};
  switch (input)
  {
    // up
    case 'w':
      newPos.y--;
      break;
    // down
    case 's':
      newPos.y++;
      break;
    // left
    case 'a':
      newPos.x--;
      break;
    // right
    case 'd':
      newPos.x++;
      break;
    case 'e':
      if (playerTarget >= 0 && entityBuffer[playerTarget]->type == Type_Item)
      {
        useItemFromBuffer(playerTarget);
        makeEntFOV(player->entity);
      }
      else if (playerTarget >= 0 && entityBuffer[playerTarget]->type == Type_Object)
      {
        Object *obj = entityBuffer[playerTarget]->parent;
        objectAction(obj->actionId);
      }
      return TRUE;
      break;
    default:
      break;
  }
  
  if (player->entity->pos.y != newPos.y || player->entity->pos.x != newPos.x)
  {
    movePlayer(newPos);
    return TRUE;
  }
  return FALSE;
}

bool combatControls(int input){
  Enemy *en = entityBuffer[playerTarget]->parent;
  switch (input){
    case 'z': // attack
      if (dealDamage(en, player->stats.attack + player->pStats.attackBase)){
        char str[96];
        giveXp(en->xpReward);
        sprintf(str, "You have killed the %s and gained %dxp.", entityBuffer[playerTarget]->name, en->xpReward);
        printMessage(str, 0);
        printMessage("", 1);
        controlsMessage(0);
        deleteFromEntityBuffer(entityBuffer[playerTarget]);
        stopClear = TRUE;
        makeEntFOV(player->entity);
        controlMode = 0;
        playerTarget = -1;
      } else {
        char str[96];
        sprintf(str, "> You have attacked the %s and delt %d damage.", entityBuffer[playerTarget]->name, clamp((player->stats.attack + player->pStats.attackBase - en->stats.defence), 0, INT_MAX));
        printMessage(str, 0);
        sprintf(str, "The %s has attacked you and delt %d damage.", entityBuffer[playerTarget]->name, clamp(en->stats.attack - player->pStats.defenceBase - player->stats.defence, 0, INT_MAX));
        takeDamage(en->stats.attack, entityBuffer[playerTarget]->name);
        printMessage(str, 1);
      }
      return FALSE;
      break;
    case 'x': // ran away
      if (randRange(1, 2) == 1){
        controlMode = 0;
        char str[64] = "> You have ran away from the ";
        printMessage(strcat(str, entityBuffer[playerTarget]->name), 0);
        en->stun = 5;
      } else {
        char str[96] = "> You have failed to run away from the ";
        printMessage(strcat(str, entityBuffer[playerTarget]->name), 0);
        sprintf(str, "The %s has attacked you and delt %d damage.", entityBuffer[playerTarget]->name, clamp(en->stats.attack - player->pStats.defenceBase - player->stats.defence, 0, INT_MAX));
        takeDamage(en->stats.attack, entityBuffer[playerTarget]->name);
        printMessage(str, 1);
      }
      return TRUE;
      break;
  }
  return FALSE;
}

bool levelUpControls(int input){
  
  printMessage("You have leveled up! Pick an ability score to improve.", 0);
  char str1[96];
  int atk = player->pStats.attackBase + player->stats.attack;
  int def = player->pStats.defenceBase + player->stats.defence;
  sprintf(str1, "  r: +ATK (%d -> %d)   t: +DEF (%d -> %d)  y: +Max HP (%d -> %d)", atk, atk + 1, def, def + 1, player->stats.maxHp, player->stats.maxHp + 10);
  printMessage(str1, 1);
  printMessage("", 2);

  switch (input){
    case 'r': // increase attack
      player->pStats.attackBase += 1;
      drawHud();
      queuedLvls -= 1;
      break;
    case 't': // increase defence
      player->pStats.defenceBase += 1;
      drawHud();
      queuedLvls -= 1;
      break;
    case 'y': // increase defence
      player->stats.maxHp += 10;
      player->stats.hp += 10;
      drawHud();
      queuedLvls -= 1;
      break;
  }
  
  if (queuedLvls <= 0){
    playerTarget = -1;
    printMessage("", 1);
    checkCollider();
  }
  return FALSE;
}

bool deathControls(int input){
  if (input == 'r'){
    free(player->entity);
    free(player);
    player = NULL;
    controlMode = 0;
    currentFloor = 1;
    resetStage();
    printMessage("", 2);
    playerTarget = -2;
    stopClear = FALSE;
  }
  printMessage("", 0);
  printMessage("", 1);
}

bool handleInput(int input) // returns whether the input that was pressed led to an action that advances the game time.
{
  int mode = controlMode;
  if (queuedLvls > 0)
  {
    mode = 2;
  }

  switch (mode){
    case 0:
      return explorationControls(input);
      break;
    case 1:;
      return combatControls(input);
      break;
    case 2:;
      return levelUpControls(input);
      break;
    case 3:;
      return deathControls(input);
      break;
    default:
      break;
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

void checkCollider()
{
  bool changedTarget = TRUE;
  int prevTarget = playerTarget;
  playerTarget = -1;
  for (int i = 0; i < sizeof(entityBuffer) / sizeof(Entity *); i++)
  {
    if (entityBuffer[i] != NULL)
    {
      if (entityBuffer[i]->pos.x == player->entity->pos.x && entityBuffer[i]->pos.y == player->entity->pos.y)
      {
        if (playerTarget == -1 || entityBuffer[playerTarget]->type != Type_Enemy)
        {
          playerTarget = i;
        }
      }
    }
  }
  if (playerTarget == prevTarget)
  {
    changedTarget = FALSE;
  }
  if (playerTarget == -1)
  {
    if(!stopClear){
      for (int i = 0; i <= 2; i++)
      {
        printMessage("", i);
      }
      controlsMessage(0);
    }
  }
  else if (entityBuffer[playerTarget]->type == Type_Enemy)
  {
    if (changedTarget)
    {
      controlsMessage(1);
      controlMode = 1;
      char str[64] = "You are being attacked by a ";
      printMessage(strcat(str, entityBuffer[playerTarget]->name), 0);
    }
  }
  else if(!stopClear)
  {
    char str[64] = "You are standing on a ";
    printMessage(strcat(str, entityBuffer[playerTarget]->name), 0);
  }
  stopClear = FALSE;
}

int getLevelXp(int level)
{
  return (2.5 * level * level) - (2.5 * level) + 10;
}

void giveXp(int amount)
{
  player->pStats.xp += amount;
  while (player->pStats.xp >= getLevelXp(player->pStats.level))
  {
    player->pStats.xp -= getLevelXp(player->pStats.level);
    queuedLvls += 1;
    player->pStats.level += 1;
  }
}

void takeDamage(int amount, char *killer)
{
  player->stats.hp -= (amount - player->pStats.defenceBase - player->stats.defence);
  if (player->stats.hp <= 0)
  {
    controlMode = 3;
    if (killer != NULL)
    {
      char str[128];
      // char name[40];
      // strcpy(name,killer);
      sprintf(str, "You've been killed by the %s! Press \"r\" to restart the game form the begining.", killer);
      printMessage(str, 2);
    }
    else
    {
      printMessage("You've died. Press \"r\" to restart the game form the begining.", 2);
    }
  }
}
