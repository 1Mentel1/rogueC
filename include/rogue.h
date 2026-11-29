#ifndef ROGUE_H
#define ROGUE_H

#include <curses.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define INT_MAX 2147483647

// Colors
#define VISIBLE_COLOR 1
#define SEEN_COLOR 2
#define PLAYER_COLOR 3
#define ENEMY_COLOR 4
#define LOOT_COLOR 5
#define SEEN_ENTITY 6

// Entity Types
#define Type_Player 0
#define Type_Item 1
#define Type_Enemy 2
#define Type_Object 3

typedef struct
{
  int y;
  int x;
} Position;

typedef struct
{
  char ch;
  bool walkable;
  int color;
  bool transparent;
  bool visible;
  bool seen;
} Tile;

typedef struct
{
  int maxHp;
  int attack;
  int defence;
  int hp;
} EntityStatistics;

typedef struct 
{
  char ch;
  char name[16];
  int maxHp;
  int attack;
  int defence;
  int xpReward;
  int cost; //Cost of spawning the enemy
} EnemyIni;

typedef struct
{
  int attackBase;
  int defenceBase;
  int level;
  int gold;
  int xp;
} PlayerStatistics;

typedef struct
{
  int height;
  int width;
  Position pos;
  Position center;
} Room;

typedef struct
{
  int type;
  void *parent;

  char ch;
  char name[16];

  Position pos;
  int color;
  bool visible;
  bool seen;
} Entity;

typedef struct
{
  Entity *entity;
  EntityStatistics stats;
  PlayerStatistics pStats;
} Player;

typedef struct
{
  Entity *entity;
  EntityStatistics stats;
  int xpReward;
  int stun;
  bool active;
} Enemy;

typedef struct
{
  Entity *entity;
  int hpHeal; //Precentage of maxHp healed
  int coinGain;
} Item;

typedef struct
{
  Entity *entity;
  int actionId;
} Object;

// draw
void drawMap(void);
void drawEntity(Entity *entity);
void drawEverything(void);
void drawPlayer(void);
void drawHud(void);
void printMessage(char newMsg[], int line);

// game
bool cursesSetup(void);
void setup(void);
void gameLoop(void);
void exitGame(void);
void resetStage(void);
void cleanMem(void);
bool addToEntityBuffer(Entity *ent);
void deleteFromEntityBuffer(Entity *ent);

// map
Tile **createMapTiles(void);
Position setupMap(void);
Object *createExit(Position start_pos);
void objectAction(int id);
void freeMap(void);

// player
void takeDamage(int amount, char *killer);
int getLevelXp(int level);
void giveXp(int amount);
Player *createPlayer(Position start_pos);
bool handleInput(int input);
void movePlayer(Position newPos);
void checkCollider();

// rooms
Room createRoom(int y, int x, int height, int width);
void addRoomToMap(Room room);
void connectRoomCenters(Position centerOne, Position centerTwo);

// fov
void makeFOV(Entity *player);
void makeEntFOV(Entity *player);
void clearFOV(Entity *player);
bool lineOfSight(Position origin, Position target);

// helpers
int clamp(int value, int min, int max);
int getDistance(Position origin, Position target);
int getManhDistance(Position origin, Position target);
int getSign(int a);
int randRange(int min, int max);
bool isInMap(int y, int x);
bool isInCircle(int y, int x, int c_y, int c_x, int rad);
char *intToStr(int num, char *returnStr);

// enemy
Enemy *createEnemy(Position start_pos, EnemyIni *ini);
int getAvailableEnemyTypes();
bool moveEnemy(Enemy *enemy);
bool dealDamage(Enemy *enemy, int dmg);

// item
Item *createItem(Position start_pos, char name[], int type, int value);
void useItem(Item *item);
void useItemFromBuffer(int buffer_id);
// externals
extern const int MAP_HEIGHT;
extern const int MAP_WIDTH;
extern int currentFloor;
extern Player *player;
extern Entity *entityBuffer[64];
extern Tile **map;
extern Entity *closestEnt[8];
extern EnemyIni enemyTypes[7];

#endif