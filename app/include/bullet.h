#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include "collision.h"
#include <stdbool.h>

typedef struct
{
    bool active;

    // Transform
    Vector2 pos;

    // Sprite
    Texture2D tex;
    Vector2 pivot;

    // Movement
    Vector2 dir;
    float speed;

    // Collsion
    collider_t coll;
} bullet_t;

void bullet_init(bullet_t* b);

void bullet_update(bullet_t* b);

void bullet_draw(bullet_t* b);

void bullet_destroy(bullet_t* b);

#endif // BULLET_H