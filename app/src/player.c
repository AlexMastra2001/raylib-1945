#include "player.h"
#include <math.h>
#include "raymath.h"

void player_init(player_t* p)
{
    // Transform
    p->pos = (Vector2){320, 430};

    // Sprite
    p->tex = LoadTexture("resources/player/myplane_strip3.png");
    p->frame = (Rectangle){0, 0, 65, 65};
    p->pivot = (Vector2){p->frame.width * 0.5f, p->frame.height * 0.5f};

    // Animation
    p->fps = 12;
    p->frame_duration = 1.0f / p->fps;
    p->current_frame = 0;
    p->frame_count = 3;
    p->timer = 0;

    // Movement
    p->dir = (Vector2){0};
    p->speed = 150.0f;
}

void player_input(player_t* p)
{
    p->dir = (Vector2){0};

    if(IsKeyDown(KEY_UP)) p->dir = Vector2Add(p->dir, (Vector2){0, -1});
    if(IsKeyDown(KEY_DOWN)) p->dir = Vector2Add(p->dir, (Vector2){0, 1});
    if(IsKeyDown(KEY_LEFT)) p->dir = Vector2Add(p->dir, (Vector2){-1, 0});
    if(IsKeyDown(KEY_RIGHT)) p->dir = Vector2Add(p->dir, (Vector2){1, 0});

    p->dir = Vector2Normalize(p->dir);
}

void player_update(player_t* p)
{
    // Movement
    float scaleFactor = p->speed * GetFrameTime();
    p->pos = Vector2Add(p->pos, Vector2Scale(p->dir, scaleFactor));

    // Keep inside screen
    Vector2 delta;
    delta.x = fmin(GetScreenWidth() - (p->pos.x + p->pivot.x), fmax(-(p->pos.x - p->pivot.x), 0));
    delta.y = fmin(GetScreenHeight() - (p->pos.y + p->pivot.y), fmax(-(p->pos.y - p->pivot.y), 0));
    p->pos = Vector2Add(p->pos, delta);

    // Animation
    p->timer += GetFrameTime();
    if (p->timer > p->frame_duration)
    {
        p->timer = 0;
        p->current_frame = ++p->current_frame % p->frame_count;
        p->frame.x = p->frame.width * p->current_frame;
    }
}

void player_draw(player_t* p)
{
    DrawTextureRec(p->tex, p->frame, Vector2Subtract(p->pos, p->pivot), WHITE);
}

void player_destroy(player_t* p)
{
    // Transform
    p->pos = (Vector2){0};

    // Sprite
    UnloadTexture(p->tex);
    p->frame = (Rectangle){0};
    p->pivot = (Vector2){0};

    // Animation
    p->fps = 0;
    p->frame_duration = 0;
    p->current_frame = 0;
    p->frame_count = 0;
    p->timer = 0;

    // Movement
    p->dir = (Vector2){0};
    p->speed = 0.0f;
}