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

    // Collision
    b->coll.active = false;
    b->coll.mask = 0;
    b->coll.bounds = (Rectangle){b->pos.x, b->pos.y, 32, 32};
    b->coll.collided = false;
}

void bullet_update(bullet_t* b)
{
    if (!b->active) return;
    if (b->coll.collided)
    {
        b->active = false;
        b->coll.active = false;
        return;
    }

    float scale_factor = b->speed * GetFrameTime();
    b->pos = Vector2Add(b->pos, Vector2Scale(b->dir, scale_factor));

    if (b->pos.y + b->pivot.y <= 0 || b->pos.y - b->pivot.y >= GetScreenHeight() - 76)
    {
        b->active = false;
        b->coll.active = false;
        return;
    }

    b->coll.bounds.x = b->pos.x - b->pivot.x;
    b->coll.bounds.y = b->pos.y - b->pivot.y;
}

void bullet_draw(bullet_t* b)
{
    if (!b->active) return;
    DrawTexture(b->tex, b->pos.x - b->pivot.x, b->pos.y - b->pivot.y, WHITE);
    // draw collider
    // DrawRectangleLines(b->coll.bounds.x, b->coll.bounds.y, b->coll.bounds.width, b->coll.bounds.height, LIME);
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

    // Collision
    b->coll.active = false;
    b->coll.bounds = (Rectangle){0};
    b->coll.layer = 0;
    b->coll.mask = 0;
    b->coll.collided = false;
}