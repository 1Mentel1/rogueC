#include <rogue.h>

EnemyIni enemyTypes[7] = {
  (EnemyIni){.ch = 'r', .name="rat", .maxHp = 4, .attack = 2, .defence = 0, .xpReward = 3, .cost = 1},
  (EnemyIni){.ch = 's', .name="slime", .maxHp = 6, .attack = 3, .defence = 0, .xpReward = 5, .cost = 1},
  (EnemyIni){.ch = 'z', .name="zombie", .maxHp = 8, .attack = 5, .defence = 1, .xpReward = 12, .cost = 3},
  (EnemyIni){.ch = 'w', .name="wolf", .maxHp = 6, .attack = 7, .defence = 0, .xpReward = 20, .cost = 5},
  (EnemyIni){.ch = 'o', .name="orc", .maxHp = 12, .attack = 6, .defence = 2, .xpReward = 45, .cost = 10},
};

int enemyTypeLevels[7] = {1,2,4,5,8};

// int num = 0;

Enemy *createEnemy(Position start_pos, EnemyIni *ini)
{
  Enemy *newEnemy = calloc(1, sizeof(Enemy));
  Entity *newEntity = calloc(1, sizeof(Entity));
  newEnemy->entity = newEntity;
  newEntity->pos.y = start_pos.y;
  newEntity->pos.x = start_pos.x;
  newEntity->ch = ini->ch;
  newEntity->color = COLOR_PAIR(ENEMY_COLOR);
  newEntity->visible = FALSE;
  newEntity->seen = FALSE;
  newEntity->type = Type_Enemy;
  newEntity->parent = newEnemy;
  newEnemy->stats.hp = ini->maxHp;
  newEnemy->stats.attack = ini->attack;
  newEnemy->stats.defence = ini->defence;
  newEnemy->xpReward = ini->xpReward;
  // char c = num + '0'; num+=1;
  strcpy(newEntity->name, ini->name);
  // strncat(newEntity->name, &c, 1);

  return newEnemy;
}

int getAvailableEnemyTypes(){
  int maxRand = -1;
  for(int i=0;i<sizeof(enemyTypeLevels)/sizeof(int);i++){
    if(&enemyTypeLevels[i] != NULL && enemyTypeLevels[i] <= currentFloor){
      maxRand++;
    } else {
      break;
    }
  }
  return maxRand;
}

bool dealDamage(Enemy *enemy, int dmg)
{ // returns true if the enemy died from the attack
  enemy->stats.hp -= dmg - (enemy->stats.defence);
  if (enemy->stats.hp <= 0)
  {
    return 1;
  }
  return 0;
}

bool moveEnemy(Enemy *enemy)
{ // Returns whether the player was reached
  Position playerPos = player->entity->pos;
  Position enemyPos = enemy->entity->pos;
  if (playerPos.x == enemyPos.x && playerPos.y == enemyPos.y){return TRUE;}
  bool canX = map[enemyPos.y][enemyPos.x + getSign(playerPos.x - enemyPos.x)].walkable == TRUE;
  bool canY = map[enemyPos.y + getSign(playerPos.y - enemyPos.y)][enemyPos.x].walkable == TRUE;
  
  if ((canX && !canY) || (abs(playerPos.x - enemyPos.x) >= abs(playerPos.y - enemyPos.y) && canX))
  {
    enemy->entity->pos.x += getSign(playerPos.x - enemyPos.x);
  }
  else if (canY)
  {
    enemy->entity->pos.y += getSign(playerPos.y - enemyPos.y);
  }

  if (playerPos.x == enemy->entity->pos.x && playerPos.y == enemy->entity->pos.y){return TRUE;}

  return FALSE;
}