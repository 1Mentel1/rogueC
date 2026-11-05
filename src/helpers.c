#include <rogue.h>

int getDistance(Position origin, Position target)
{ 
    double dy, dx;
    int distance;
    dx = target.x - origin.x;
    dy = target.y - origin.y;
    distance = floor(sqrt((dx * dx) + (dy * dy)));

    return distance;
}

int getManhDistance(Position origin, Position target){
    return abs(origin.x - target.x) + abs (origin.y - target.y);
}

int getSign(int a){
    return (a < 0) ? -1 : 1;
}

int randRange(int min, int max){
    return rand()%(max-min+1)+min;
}

bool isInMap(int y, int x)
{ 
  return ((0 <= y && y < MAP_HEIGHT) && (0 <= x && x < MAP_WIDTH));
}

bool isInCircle(int y, int x, int c_y, int c_x, int rad){
    return ((x-c_x)*(x-c_x)+(y-c_y)*(y-c_y)) < rad*rad;
}