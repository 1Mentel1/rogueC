#include <rogue.h>

Position maxRoomSize = {8,15};
Position exitPos = {0,0};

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
        tiles[y][x].protected = FALSE;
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
  map[ent->pos.y][ent->pos.x].protected = TRUE;
  if(map[ent->pos.y][ent->pos.x].protected){
    char str[12];
    printMessage(intToStr(ent->pos.x,str));
  }
}

void spawnEnemies(Room* rooms,int n,int count){
  int a;
  Position randPos = {0,0};
  for(int i = 0; i < count; i++){
    while(TRUE){
      a = randRange(1,n-1);
      randPos.x = randRange(rooms[a].pos.x,rooms[a].pos.x+rooms[a].width-1);
      randPos.y = randRange(rooms[a].pos.y,rooms[a].pos.y+rooms[a].height-1);
      if(!(exitPos.x == randPos.x && exitPos.x == randPos.y) && !isInCircle(randPos.y,randPos.x,rooms[0].center.y,rooms[0].center.x,10)){
        //if(map != NULL && !(map[randPos.x][randPos.y].protected)){
          addToEntityBuffer(createEnemy(randPos,'r',"rat")->entity);
        //}
        
        break;
      }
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
      //addToEntityBuffer(createEnemy(rooms[i].center, 'r', "rat")->entity);
      addToEntityBuffer(createItem(rooms[i].pos, "pile of gold", 0, randRange(5,20))->entity);
    }

    if (i > 0){
       connectRoomCenters(rooms[i-1].center, rooms[i].center);
    }
  }

  start_pos.y = rooms[0].center.y;
  start_pos.x = rooms[0].center.x;
  genExit(rooms,n_rooms);
  spawnEnemies(rooms,n_rooms,randRange(5,8));

  free(rooms);

  return start_pos;
}

void freeMap(void)
{ 
  for (int y = 0; y < MAP_HEIGHT; y++)
  { 
    free(map[y]);
  } 
  free(map);
} 

void objectAction(int id){
  switch (id)
  {
  case 0:
    resetStage();
    break;
  default:
    break;
  }
}