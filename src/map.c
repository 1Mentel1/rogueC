#include <rogue.h>

Position maxRoomSize = {8,15};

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
      addToEntityBuffer(createEnemy(rooms[i].center, 'r', "rat")->entity);
      addToEntityBuffer(createItem(rooms[i].pos, "pile of gold", 0, randRange(5,20))->entity);
    }

    if (i > 0){
       connectRoomCenters(rooms[i-1].center, rooms[i].center);
    }
  }

  start_pos.y = rooms[0].center.y;
  start_pos.x = rooms[0].center.x;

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