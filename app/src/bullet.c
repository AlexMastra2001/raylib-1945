#include "bullet.h"
#include "raymath.h"

void bullet_init(bullet_t* b)
{
    b->active = false;

    // Transform
    b->pos = (Vector2){0};

    // Sprite
    b->pivot = (Vector2){32 * 0.5f};

    // Movement
    b->dir = (Vector2){0, -1};
    b->speed = 180.0f;
}

void bullet_update(bullet_t* b)
{
    float scale_factor = b->speed * GetFrameTime();
    b->pos = Vector2Add(b->pos, Vector2Scale(b->dir, scale_factor));

    switch ((int)b->dir.y)
    {
        case -1:
            if (b->pos.y + b->pivot.y <= 0) b->active = false;
            break;
        case 1:
            break;
        default:
            break;
    }
}

void bullet_draw(bullet_t* b)
{
    DrawTexture(b->tex, b->pos.x - b->pivot.x, b->pos.y - b->pivot.y, WHITE);
}

void bullet_destroy(bullet_t* b)
{
    b->active = false;

    // Transform
    b->pos = (Vector2){0};

    // Sprite
    b->pivot = (Vector2){0};

    // Movement
    b->dir = (Vector2){0};
    b->speed = 0;
}