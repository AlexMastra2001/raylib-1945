#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"
#include "aiv_list.h"
#include <stdbool.h>

typedef enum
{
    PLAYER = 1,
    ENEMY = 2,
    PLAYER_BULLET = 4,
    ENEMY_BULLET = 8
} CollisionLayer;

typedef struct
{
    bool active;
    Rectangle bounds;
    CollisionLayer layer;
    char mask;
    bool collided;
} collider_t;

typedef struct
{
    aiv_list_t colliders;
} collision_manager_t;

void collision_manager_init(collision_manager_t* cm);

void collision_manager_sub(collision_manager_t* cm, collider_t* c);

void collision_manager_unsub(collision_manager_t* cm, collider_t* c);

void collision_manager_update(collision_manager_t* cm);

void collision_manager_destroy(collision_manager_t* cm);

#endif // COLLISION_h