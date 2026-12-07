#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib.h"

#define NUM_ISLES 3

typedef struct
{
    // Transform
    Vector2 pos;

    // Sprite
    Vector2 pivot;
} island_t;

typedef struct
{
    // Transform
    Vector2 pos1;
    Vector2 pos2;

    // Tiles
    Texture2D tile_tex;
    Vector2 tile_count;

    // Isles
    island_t* isles;

    // Movement
    float speed;
} background_t;

void background_init(background_t* bg);

void background_update(background_t* bg);

void background_draw(background_t* bg);

void background_destroy(background_t* bg);

#endif // BACKGROUND_H