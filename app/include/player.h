#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

typedef struct
{
    // Transform
    Vector2 pos;

    // Sprite
    Texture2D tex;
    Vector2 pivot;
    Rectangle frame;

    // Animation
    int fps;
    float frame_duration;
    int current_frame;
    int frame_count;
    float timer;

    // Movement
    Vector2 dir;
    float speed;
} player_t;

void player_init(player_t* p);

void player_input(player_t* p);

void player_update(player_t* p);

void player_draw(player_t* p);

void player_destroy(player_t* p);

#endif // PLAYER_H