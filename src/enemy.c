#include <rogue.h>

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