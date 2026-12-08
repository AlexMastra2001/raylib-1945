#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib.h"

#define NUM_ISLE_TEX 3

typedef struct
{
    // Transform
    Vector2 pos1;
    Vector2 pos2;

    // Tiles
    Texture2D tile_tex;
    Vector2 tile_count;

    // Isles
    Texture2D isle_texs[NUM_ISLE_TEX];
    Vector2 isle_size;
    Vector2 isle_tile_count;
    int isle_count1;
    int isle_count2;
    int* isle_tiles1;
    int* isle_tiles2;

    // Movement
    float speed;
} background_t;

void background_init(background_t* bg);

void background_update(background_t* bg);

void background_draw(background_t* bg);

void background_destroy(background_t* bg);

#endif // BACKGROUND_H