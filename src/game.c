#include <rogue.h>

bool cursesSetup(void)
{
  initscr();
  noecho();
  curs_set(0);

  if (has_colors())
  {
    start_color();

    init_pair(VISIBLE_COLOR, COLOR_WHITE, COLOR_BLACK);
    init_pair(SEEN_COLOR, COLOR_CYAN, COLOR_BLACK);
    init_pair(PLAYER_COLOR, COLOR_GREEN, COLOR_BLACK);
    init_pair(ENEMY_COLOR, COLOR_RED, COLOR_BLACK);
    init_pair(LOOT_COLOR, COLOR_YELLOW, COLOR_BLACK);
    init_pair(SEEN_ENTITY, COLOR_MAGENTA, COLOR_BLACK);
    return 1;
  } else {
    mvprintw(20, 50, "Error: This system doesn't support color.");
    getch();
    return 0;
  }
}

void setup(){
  Position start_pos = {};
  cursesSetup();
  srand(time(NULL));

  freeMap();
  map = createMapTiles();
  start_pos = setupMap();

  if (player == NULL){
    player = createPlayer(start_pos);
  } else {
    player->entity->pos = start_pos;
  }
}

void handleEnemies(void){
  bool attackingPlayer = FALSE;
  for (int i = 0; i < (sizeof(entityBuffer) / sizeof(Entity *)); i++)
  {
    if (entityBuffer[i] != NULL && entityBuffer[i]->type == Type_Enemy)
    {
      Enemy *en = entityBuffer[i]->parent;
      en->stun -= 1;

      if(getManhDistance(entityBuffer[i]->pos, player->entity->pos) < 10
       && en->stun <= 0
       && (en->active || lineOfSight(player->entity->pos,entityBuffer[i]->pos))
       && (attackingPlayer == FALSE || getManhDistance(entityBuffer[i]->pos, player->entity->pos) > 1)
      )
      {
        en->active = TRUE;
        if (moveEnemy(entityBuffer[i]->parent)){attackingPlayer = TRUE;}
      }
      
    }
  }
}

void gameLoop(void)
{
  int ch;
  makeFOV(player->entity);
  drawEverything();

  while (ch = getch()){
    if (ch == '\t'){break;}

    if (handleInput(ch)){
      handleEnemies();
      checkCollider();
    }
    drawEverything();
  }
}

void exitGame(void){
  endwin();
  free(player->entity);
  free(player);
  cleanMem();
}

bool addToEntityBuffer(Entity *ent){
  int i = 0;
  while (i <= sizeof(entityBuffer) / sizeof(Entity *)){
    if (entityBuffer[i] == NULL){
      entityBuffer[i] = ent;
      return 1;
    }
    i += 1;
  }
  return 0;
}

void cleanMem(void){
  for (int i = 0; i < sizeof(entityBuffer) / sizeof(Entity *); i++){
    if (entityBuffer[i] != NULL){
      if (entityBuffer[i]->parent != NULL){
        free(entityBuffer[i]->parent);
      }
      free(entityBuffer[i]);
      entityBuffer[i] = NULL;
    }
  }
  freeMap();
}

void resetStage(){
  cleanMem();
  setup();
  makeFOV(player->entity);
  drawEverything();
}

void deleteFromEntityBuffer(Entity *ent){
  for (int i = 0; i < sizeof(entityBuffer) / sizeof(Entity *); i++){
    if (ent == entityBuffer[i]){
      if (entityBuffer[i]->parent != NULL){
        free(entityBuffer[i]->parent);
      }
      free(entityBuffer[i]);
      entityBuffer[i] = NULL;
      break;
    }
  }
}