#include <rogue.h>

Position maxRoomSize = {8,15};
Position exitPos = {0,0};

EnemyIni enemyTypes[7] = {
  (EnemyIni){.ch = 'r', .name="rat", .maxHp = 4, .attack = 2, .defence = 0, .xpReward = 3, .cost = 1},
  (EnemyIni){.ch = 's', .name="slime", .maxHp = 6, .attack = 3, .defence = 0, .xpReward = 5, .cost = 1},
  (EnemyIni){.ch = 'z', .name="zombie", .maxHp = 4, .attack = 5, .defence = 1, .xpReward = 12, .cost = 3},
  (EnemyIni){.ch = 'w', .name="wolf", .maxHp = 6, .attack = 7, .defence = 0, .xpReward = 20, .cost = 5},
  (EnemyIni){.ch = 'o', .name="orc", .maxHp = 12, .attack = 6, .defence = 2, .xpReward = 45, .cost = 10},
};

int enemyTypeLevels[7] = {1,2,4,5,8};

Tile** createMapTiles(void)
{ 
  Tile** tiles = calloc(MAP_HEIGHT, sizeof(Tile*));

  for (int y = 0; y < MAP_HEIGHT; y++){ 
    tiles[y] = calloc(MAP_WIDTH, sizeof(Tile));
    for (int x = 0; x < MAP_WIDTH; x++){ 
        tiles[y][x].ch = '#';
        tiles[y][x].walkable = FALSE;
        tiles[y][x].color = COLOR_PAIR(VISIBLE_COLOR);
        tiles[y][x].transparent = FALSE;
        tiles[y][x].visible = FALSE;
        tiles[y][x].seen = FALSE;
    }
  } 

  return tiles;
} 

Object* createExit(Position start_pos){
  Object* newObject = calloc(1, sizeof(Object));
  Entity* newEntity = calloc(1, sizeof(Entity));
  newObject->entity = newEntity;
  newEntity->pos.y = start_pos.y;
  newEntity->pos.x = start_pos.x;
  newEntity->ch = 'E';
  newEntity->color = COLOR_PAIR(LOOT_COLOR);
  strcpy(newEntity->name,"Exit");
  newEntity->visible = FALSE;
  newEntity->seen = FALSE;
  newEntity->type = Type_Object;
  newEntity->parent = newObject;
  newObject->actionId = 0;

  return newObject;
} 

void genExit(Room* rooms,int n){
  int max = 0;
  int maxId = -1;
  for(int i = 1; i < n; i++){
    int dist = getDistance(rooms[0].pos,rooms[i].pos);
    if(dist>max){
      max = dist;
      maxId = i;
    }
  }
  exitPos = rooms[maxId].center;
  Entity* ent = createExit(rooms[maxId].center)->entity;
  addToEntityBuffer(ent);
}

Position getRandomOpenTile(Room* rooms, int n){
  int a = randRange(1,n-1);
  Position pos = {randRange(rooms[a].pos.y,rooms[a].pos.y+rooms[a].height-1),randRange(rooms[a].pos.x,rooms[a].pos.x+rooms[a].width-1)};
  return pos;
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

void spawnEnemies(Room* rooms,int n, int budget,int maxCount){
  Position randPos = {0,0};
  int id = 0;
  int rand = 0;
  int maxRand = getAvailableEnemyTypes();
  while(budget > 0 && id < maxCount){
    randPos = getRandomOpenTile(rooms, n);
    if(!(exitPos.x == randPos.x && exitPos.x == randPos.y) && !isInCircle(randPos.y,randPos.x,rooms[0].center.y,rooms[0].center.x,10)){
      rand = randRange(0,maxRand);
      addToEntityBuffer(createEnemy(randPos,&enemyTypes[rand])->entity);
      budget -= enemyTypes[rand].cost;
      id++;
    }
  }
}

void spawnLoot(Room* rooms,int n,int count){
  Position randPos = {0,0};
  int i = 0;
  while(i<count){
    randPos = getRandomOpenTile(rooms, n);
    if(!(exitPos.x == randPos.x && exitPos.x == randPos.y) && !isInCircle(randPos.y,randPos.x,rooms[0].center.y,rooms[0].center.x,5)){
      int r = randRange(1,4);
      if(r == 1){
        addToEntityBuffer(createItem(randPos, "healing potion s", 1, 20)->entity);
      } else {
        addToEntityBuffer(createItem(randPos, "pile of gold", 0, randRange(5,20))->entity);
      }
      i++;
    }
  }
}

Position setupMap(void)
{
  int y, x, height, width, n_rooms;
  n_rooms =  randRange(7,12);
  Room* rooms = calloc(n_rooms, sizeof(Room));
  Position start_pos;
  
  for (int i = 0; i < n_rooms; i++){
    y = randRange(1,MAP_HEIGHT-maxRoomSize.y-1);
    x = randRange(1,MAP_WIDTH-maxRoomSize.x-1);
    height = randRange(3,maxRoomSize.y);
    width = randRange(5,maxRoomSize.x);
    rooms[i] = createRoom(y, x, height, width);
    addRoomToMap(rooms[i]);

    if (i > 0){
       connectRoomCenters(rooms[i-1].center, rooms[i].center);
    }
  }

  start_pos.y = rooms[0].center.y;
  start_pos.x = rooms[0].center.x;
  
  genExit(rooms,n_rooms);
  spawnLoot(rooms,n_rooms,randRange(10,15));
  spawnEnemies(rooms,n_rooms, 10+(4*currentFloor), clamp((randRange(5,8)+currentFloor),0,20) );

  free(rooms);

  return start_pos;
}

void freeMap(void)
{ 
  if(map != NULL){
    for (int y = 0; y < sizeof(map)/sizeof(map[0]); y++)
    { 
      for (int x = 0; x < sizeof(map[y])/sizeof(map[y][0]); x++){free(&(map[y][x]));}
      free(map[y]);
    } 
    free(map);
  }
} 

void objectAction(int id){
  switch (id)
  {
  case 0:
    currentFloor+=1;
    resetStage();
    break;
  default:
    break;
  }
}