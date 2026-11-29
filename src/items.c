#include <rogue.h>

Item* createItem(Position start_pos, char name[], int type, int value){
    Item* newItem = calloc(1, sizeof(Item));
    Entity* newEntity = calloc(1, sizeof(Entity));
    newItem->entity = newEntity;
    newEntity->pos.y = start_pos.y;
    newEntity->pos.x = start_pos.x;
    newEntity->color = COLOR_PAIR(LOOT_COLOR);
    newEntity->visible = FALSE;
    newEntity->seen = FALSE;
    strcpy(newEntity->name,name);
    newEntity->type = Type_Item;
    newEntity->parent = newItem;

    switch (type)
    {
    case 0:
        newItem->coinGain=value;
        newEntity->ch='G';
        break;
    case 1:
        newItem->hpHeal=value;
        newEntity->ch='H';
        break;
    default: break;
    }

    return newItem;
}

void useItem(Item* item){
    player->pStats.gold+= item->coinGain;
    player->stats.hp = clamp((player->stats.maxHp*item->hpHeal/100)+player->stats.hp,0,player->stats.maxHp);
    deleteFromEntityBuffer(item->entity);
}

void useItemFromBuffer(int buffer_id){
    if(buffer_id>=0 && buffer_id < sizeof(entityBuffer)/sizeof(Entity*) && entityBuffer[buffer_id] != NULL){
        useItem(entityBuffer[buffer_id]->parent);
        entityBuffer[buffer_id] = NULL;
    }
}