#include "background.h"
#include "raymath.h"
#include <math.h>

void background_init(background_t* bg)
{
    // Transform
    bg->pos1 = (Vector2){0};
    
    // Tiles
    bg->tile_tex = LoadTexture("resources/map/water.png");
    bg->tile_count.x = ceil(GetScreenWidth() / bg->tile_tex.width);
    bg->tile_count.y = ceil(GetScreenHeight() / bg->tile_tex.height);

    // Transform cont.
    bg->pos2 = (Vector2){0, -(bg->tile_count.y * bg->tile_tex.height)};

    // Isles

    // Movement
    bg->speed = 50.0f;
}

void background_update(background_t* bg)
{
    bg->pos1.y += bg->speed * GetFrameTime();
    bg->pos2.y += bg->speed * GetFrameTime();

    if (bg->pos1.y > GetScreenHeight())
    {
        bg->pos1.y = -(bg->tile_count.y * bg->tile_tex.height);
    }

    if (bg->pos2.y > GetScreenHeight())
    {
        bg->pos2.y = -(bg->tile_count.y * bg->tile_tex.height);
    }
}

void background_draw(background_t* bg)
{
    for (int y = 0; y < bg->tile_count.y; ++y)
    {
        for (int x = 0; x < bg->tile_count.x; ++x)
        {
            DrawTexture(bg->tile_tex, bg->pos1.x + x * bg->tile_tex.width, bg->pos1.y + y * bg->tile_tex.height, WHITE);
            DrawTexture(bg->tile_tex, bg->pos2.x + x * bg->tile_tex.width, bg->pos2.y + y * bg->tile_tex.height, WHITE);
        }
    }
}

void background_destroy(background_t* bg)
{
    // Transform
    bg->pos1 = (Vector2){0};
    bg->pos2 = (Vector2){0};

    // Tiles
    UnloadTexture(bg->tile_tex);
    bg->tile_count = (Vector2){0};

    // Isles

    // Movement
    bg->speed = 0;
}