#include <rogue.h>

//int num = 0;

Enemy* createEnemy(Position start_pos, char symbol, char name[])
{
  Enemy* newEnemy = calloc(1, sizeof(Enemy));
  Entity* newEntity = calloc(1, sizeof(Entity));
  newEnemy->entity = newEntity;
  newEntity->pos.y = start_pos.y;
  newEntity->pos.x = start_pos.x;
  newEntity->ch = symbol;
  newEntity->color = COLOR_PAIR(ENEMY_COLOR);
  newEntity->visible = FALSE;
  newEntity->seen = FALSE;
  newEntity->type = Type_Enemy;
  newEntity->parent = newEnemy;
  //char c = num + '0'; num+=1;
  strcpy(newEntity->name, name);
  //strncat(newEntity->name, &c, 1);
  
  return newEnemy;
}