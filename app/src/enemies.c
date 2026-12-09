#include "enemies.h"
#include "raymath.h"
#include <stdlib.h>

void enemy_init(enemy_t* e)
{
    e->active = false;

    // Transform
    e->pos = (Vector2){320, 240};

    // Sprite
    e->frame = (Rectangle){0, 0, 32, 32};
    e->pivot = (Vector2){e->frame.width * 0.5f, e->frame.height * 0.5f};

    // Animation
    e->fps = 12;
    e->frame_duration = 1.0f / e->fps;
    e->current_frame = 0;
    e->frame_count = 3;
    e->timer = 0;

    // Movement
    e->speed = 120.0f;

    // Collision
    e->coll.bounds = (Rectangle){e->pos.x, e->pos.y, e->frame.width, e->frame.height};
    e->coll.layer = ENEMY;
    e->coll.mask |= (PLAYER | PLAYER_BULLET);
    e->coll.collided = false;
}

void enemy_update(enemy_t* e)
{
    if (e->coll.collided)
    {
        e->active = false;
        return;
    }

    // Movement
    float scale_factor = e->speed * GetFrameTime();
    e->pos = Vector2Add(e->pos, Vector2Scale((Vector2){0, 1}, scale_factor));

    // Deactivate if out of screen
    if (e->pos.y - e->pivot.y >= GetScreenHeight() - 76)
    {
        e->active = false;
        return;
    }

    // Animation
    e->timer += GetFrameTime();
    if (e->timer > e->frame_duration)
    {
        e->timer = 0;
        e->current_frame = ++e->current_frame % e->frame_count;
        e->frame.x = e->frame.width * e->current_frame;
    }

    e->coll.bounds.x = e->pos.x;
    e->coll.bounds.y = e->pos.y;
}

void enemy_draw(enemy_t* e)
{
    DrawTextureRec(e->tex, e->frame, Vector2Subtract(e->pos, e->pivot), WHITE);
}

void enemy_destroy(enemy_t* e)
{
    // Transform
    e->pos = (Vector2){0};

    // Sprite
    e->frame = (Rectangle){0};
    e->pivot = (Vector2){0};

    // Animation
    e->fps = 0;
    e->frame_duration = 0;
    e->current_frame = 0;
    e->frame_count = 0;
    e->timer = 0;

    // Movement
    e->speed = 0.0f;

    // Collision
    e->coll.bounds = (Rectangle){0};
    e->coll.layer = 0;
    e->coll.mask = 0;
    e->coll.collided = false;
}

void enemy_manager_init(enemy_manager_t* em)
{
    aiv_queue_init(&em->pool, sizeof(enemy_t));
    // populate pool
    em->pool_size = 15;
    for (int i = 0; i < em->pool_size; ++i)
    {
        enemy_t e;
        enemy_init(&e);
        aiv_queue_enqueue(&em->pool, &e);
    }
    // init list
    aiv_list_init(&em->active);

    // Spawn
    em->next_spawn = 1.5f + (rand() / RAND_MAX) * 3.5f;
    em->timer = 0;

    // Texture
    char tex_path[40];
    for (int i = 0; i < NUM_ENEMY_TEX; ++i)
    {
        snprintf(tex_path, sizeof(tex_path), "resources/enemy/enemy%d_strip3.png", i + 1);
        em->en_texs[i] = LoadTexture(tex_path);
    }
}

void enemy_manager_update(enemy_manager_t* em, collision_manager_t* cm)
{
    // remove inactive from list
    aiv_list_node_t* current = em->active.head;
    while (current != NULL)
    {
        enemy_t* e = (enemy_t*)current->data;
        if (!e->active)
        {
            aiv_list_remove(&em->active, e);
            aiv_queue_enqueue(&em->pool, e);
            collision_manager_unsub(cm, &e->coll);
        }
        current = current->next;
    }
    // spawn enemy if spawn timer ended and queue not empty
    em->timer += GetFrameTime();
    if (!aiv_queue_is_empty(&em->pool) && em->timer >= em->next_spawn)
    {
        em->next_spawn = 1.5f + (rand() / RAND_MAX) * 3.5f;
        em->timer = 0;
        enemy_t* e = (enemy_t*)aiv_queue_dequeue(&em->pool);
        e->pos = (Vector2){GetRandomValue(30, 610), GetRandomValue(-80, -30)};
        e->active = true;
        e->coll.collided = false;
        e->tex = em->en_texs[GetRandomValue(0, NUM_ENEMY_TEX - 1)];
        aiv_list_add(&em->active, e);
        collision_manager_sub(cm, &e->coll);
    }
    // update active enemies
    for (int i = 0; i < em->active.count; ++i)
    {
        enemy_update((enemy_t*)aiv_list_at(&em->active, i));
    }
}

void enemy_manager_draw(enemy_manager_t* em)
{
    // draw only active enemies
    for (int i = 0; i < em->active.count; ++i)
    {
        enemy_draw((enemy_t*)aiv_list_at(&em->active, i));
    }
}

void enemy_manager_destroy(enemy_manager_t* em, collision_manager_t* cm)
{
    while (!aiv_queue_is_empty(&em->pool))
    {
        enemy_destroy((enemy_t*)aiv_queue_dequeue(&em->pool));
    }
    aiv_queue_destroy(&em->pool);

    for (int i = 0; i < em->active.count; ++i)
    {
        enemy_t* e = (enemy_t*)aiv_list_at(&em->active, i);
        collision_manager_unsub(cm, &e->coll);
        enemy_destroy(e);
    }
    aiv_list_destroy(&em->active);

    // Spawn
    em->next_spawn = 0;
    em->timer = 0;

    // Texture
    for (int i = 0; i < NUM_ENEMY_TEX; ++i)
    {
        UnloadTexture(em->en_texs[i]);
    }
}