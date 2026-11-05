#ifndef ROGUE_H
#define ROGUE_H

#include <curses.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

//COLORS
#define VISIBLE_COLOR 1
#define SEEN_COLOR 2
#define PLAYER_COLOR 3
#define ENEMY_COLOR 4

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
  int level;
  int hp;
  int maxHp;
  int gold;
} EntityStatistics;

typedef struct
{
  int height; 
  int width;
  Position pos;
  Position center;
} Room;

typedef struct
{
  Position pos;
  char ch;
  int color;
} Entity;

typedef struct
{
  Entity* entity;
  EntityStatistics stats;
} Player;


//draw
void drawMap(void);
void drawEntity(Entity* entity);
void drawEverything(void);
void drawHud(void);

//game
bool cursesSetup(void);
void setup(void);
void gameLoop(void);
void exitGame(void);

//map
Tile** createMapTiles(void);
Position setupMap(void);
void freeMap(void);

//player
Player* createPlayer(Position start_pos);
void handleInput(int input);
void movePlayer(Position newPos);

//rooms
Room createRoom(int y, int x, int height, int width);
void addRoomToMap(Room room);
void connectRoomCenters(Position centerOne, Position centerTwo);

//fov
void makeFOV(Entity* player);
void clearFOV(Entity* player);
bool lineOfSight(Position origin, Position target);

//helpers
int getDistance(Position origin, Position target);
int getManhDistance(Position origin, Position target);
int getSign(int a);
int randRange(int min, int max);
bool isInMap(int y, int x);
void printMessage(char newMsg[]);

// externals
extern const int MAP_HEIGHT;
extern const int MAP_WIDTH;
extern Player* player;
extern Tile** map;

#endif