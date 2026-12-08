#include "background.h"
#include "raymath.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

void __spawn_isles_internal(background_t* bg, int bg_id)
{
    int num = GetRandomValue(5, 8);
    int counter = 0;
    int* arr = NULL;
    switch(bg_id)
    {
        case 1:
            bg->isle_count1 = num;
            arr = bg->isle_tiles1;
            break;
        case 2:
            bg->isle_count2 = num;
            arr = bg->isle_tiles2;
            break;
        default:
            return;
    }

    int tot_count = bg->isle_tile_count.x * bg->isle_tile_count.y;
    for (int i = 0; i < tot_count; ++i)
    {
        arr[i] = -1;
        if (counter >= num) continue;
        int tot_left = tot_count - i;
        int find_left = num - counter;
        if (GetRandomValue(0, tot_left - 1) < find_left)
        {
            arr[i] = GetRandomValue(0, NUM_ISLE_TEX - 1);
            counter++;
        }
    }
}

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
    char tex_path[30];
    for (int i = 0; i < NUM_ISLE_TEX; ++i)
    {
        snprintf(tex_path, sizeof(tex_path), "resources/map/island%d.png", i + 1);
        bg->isle_texs[i] = LoadTexture(tex_path);
    }
    bg->isle_size = (Vector2){68 * 2, 64 * 2};
    bg->isle_tile_count.x = ceil(GetScreenWidth() / bg->isle_size.x);
    bg->isle_tile_count.y = ceil(GetScreenHeight() / bg->isle_size.y);
    bg->isle_tiles1 = (int*)malloc(bg->isle_tile_count.x * bg->isle_tile_count.y * sizeof(int));
    bg->isle_tiles2 = (int*)malloc(bg->isle_tile_count.x * bg->isle_tile_count.y * sizeof(int));
    __spawn_isles_internal(bg, 1);
    __spawn_isles_internal(bg, 2);

    // Movement
    bg->speed = 50.0f;
}

void background_update(background_t* bg)
{
    bg->pos1.y += bg->speed * GetFrameTime();
    bg->pos2.y += bg->speed * GetFrameTime();

    if (bg->pos1.y > GetScreenHeight())
    {
        bg->pos1.y = bg->pos2.y-(bg->tile_count.y * bg->tile_tex.height);
        __spawn_isles_internal(bg, 1);
    }

    if (bg->pos2.y > GetScreenHeight())
    {
        bg->pos2.y = bg->pos1.y-(bg->tile_count.y * bg->tile_tex.height);
        __spawn_isles_internal(bg, 2);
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

    for (int y = 0; y < bg->isle_tile_count.y; ++y)
    {
        for (int x = 0; x < bg->isle_tile_count.x; ++x)
        {
            int index = y * bg->isle_tile_count.x + x;
            int tex_id1 = bg->isle_tiles1[index];
            int tex_id2 = bg->isle_tiles2[index];
            if (tex_id1 >= 0)
            {
                DrawTexture(bg->isle_texs[tex_id1], bg->pos1.x + x * bg->isle_size.x, bg->pos1.y + y * bg->isle_size.y, WHITE);
            }
            if (tex_id2 >= 0)
            {
                DrawTexture(bg->isle_texs[tex_id2], bg->pos2.x + x * bg->isle_size.x, bg->pos2.y + y * bg->isle_size.y, WHITE);
            }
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
    for (int i = 0; i < NUM_ISLE_TEX; ++i)
    {
        UnloadTexture(bg->isle_texs[i]);
    }
    bg->isle_size = (Vector2){0};
    bg->isle_tile_count = (Vector2){0};
    bg->isle_count1 = 0;
    bg->isle_count2 = 0;
    free(bg->isle_tiles1);
    bg->isle_tiles1 = NULL;
    free(bg->isle_tiles2);
    bg->isle_tiles2 = NULL;

    // Movement
    bg->speed = 0;
}