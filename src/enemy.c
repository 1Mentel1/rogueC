#include <rogue.h>

Enemy* createEnemy(Position start_pos, char symbol, char name[])
{
  Enemy* newEnemy = calloc(1, sizeof(Enemy));
  Entity* newEntity = calloc(1, sizeof(Entity));
  //Player* newPlayer = calloc(1, sizeof(Player));
  newEnemy->entity = newEntity;
  newEnemy->entity->pos.y = start_pos.y;
  newEnemy->entity->pos.x = start_pos.x;
  newEnemy->entity->ch = symbol;
  newEnemy->entity->color = COLOR_PAIR(ENEMY_COLOR);
  newEnemy->entity->visible = FALSE;
  newEnemy->entity->seen = FALSE;
  
  return newEnemy;
}