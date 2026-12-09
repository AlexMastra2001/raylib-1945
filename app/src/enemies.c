#include "enemies.h"
#include "raymath.h"
#include "bullet.h"
#include <stdlib.h>
#include <stdio.h>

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
}

void enemy_update(enemy_t* e)
{
    // Deactivate if out of screen
    if (e->pos.y - e->pivot.y >= GetScreenHeight())
    {
        e->active = false;
    }

    // Movement
    float scale_factor = e->speed * GetFrameTime();
    e->pos = Vector2Add(e->pos, Vector2Scale((Vector2){0, 1}, scale_factor));

    // Animation
    e->timer += GetFrameTime();
    if (e->timer > e->frame_duration)
    {
        e->timer = 0;
        e->current_frame = ++e->current_frame % e->frame_count;
        e->frame.x = e->frame.width * e->current_frame;
    }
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

    // Shoot
    em->bullet_tex = LoadTexture("resources/enemy/enemybullet1.png");
    aiv_list_init(&em->active_bullets);
    aiv_queue_init(&em->bullet_pool, sizeof(bullet_t));
    em->bullet_pool_size = 20;
    for (int i = 0; i < em->bullet_pool_size; ++i)
    {
        bullet_t b;
        bullet_init(&b);
        b.tex = em->bullet_tex;
        b.dir = (Vector2){0, 1};
        aiv_queue_enqueue(&em->bullet_pool, &b);
    }
    em->shoot_offset = (Vector2){0, 16};
    em->shoot_cooldown = 0.7f + (rand() / RAND_MAX) * 1.7f;
    em->shoot_timer = 0;
}

void enemy_manager_update(enemy_manager_t* em)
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
        }
        current = current->next;
    }
    // remove inactive bullets from list
    current = em->active_bullets.head;
    while (current != NULL)
    {
        bullet_t* b = (bullet_t*)current->data;
        if (!b->active)
        {
            aiv_list_remove(&em->active_bullets, b);
            aiv_queue_enqueue(&em->bullet_pool, b);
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
        e->tex = em->en_texs[GetRandomValue(0, NUM_ENEMY_TEX - 1)];
        aiv_list_add(&em->active, e);
    }
    // Shoot
    em->shoot_timer += GetFrameTime();
    if (!aiv_queue_is_empty(&em->bullet_pool) && !aiv_list_is_empty(&em->active) && em->shoot_timer >= em->shoot_cooldown)
    {
        em->shoot_cooldown = 0.7f + (rand() / RAND_MAX) * 1.7f;
        em->shoot_timer = 0;
        
        int min = em->bullet_pool.count < em->active.count ? em->bullet_pool.count : em->active.count;
        int num_bullets = GetRandomValue(1, min);
        int counter = 0;
        for (int i = 0; i < em->active.count; ++i)
        {
            if (counter >= num_bullets) break;
            int tot_left = em->active.count - i;
            int find_left = num_bullets - counter;
            if (GetRandomValue(0, tot_left - 1) < find_left)
            {
                bullet_t* b = (bullet_t*)aiv_queue_dequeue(&em->bullet_pool);
                b->pos = Vector2Add(((enemy_t*)aiv_list_at(&em->active, i))->pos, em->shoot_offset);
                b->active = true;
                aiv_list_add(&em->active_bullets, b);
                counter++;
            }
        }
    }
    // update active enemies
    for (int i = 0; i < em->active.count; ++i)
    {
        enemy_update((enemy_t*)aiv_list_at(&em->active, i));
    }
    // update active bullets
    for (int i = 0; i < em->active_bullets.count; ++i)
    {
        bullet_update((bullet_t*)aiv_list_at(&em->active_bullets, i));
    }
}

void enemy_manager_draw(enemy_manager_t* em)
{
    // draw only active enemies
    for (int i = 0; i < em->active.count; ++i)
    {
        enemy_draw((enemy_t*)aiv_list_at(&em->active, i));
    }
    // draw only active bullets
    for (int i = 0; i < em->active_bullets.count; ++i)
    {
        bullet_draw((bullet_t*)aiv_list_at(&em->active_bullets, i));
    }
}

void enemy_manager_destroy(enemy_manager_t* em)
{
    while (!aiv_queue_is_empty(&em->pool))
    {
        enemy_destroy((enemy_t*)aiv_queue_dequeue(&em->pool));
    }
    aiv_queue_destroy(&em->pool);

    for (int i = 0; i < em->active.count; ++i)
    {
        enemy_destroy((enemy_t*)aiv_list_at(&em->active, i));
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

    // Shoot
    UnloadTexture(em->bullet_tex);
    while (!aiv_queue_is_empty(&em->bullet_pool))
    {
        bullet_destroy((bullet_t*)aiv_queue_dequeue(&em->bullet_pool));
    }
    aiv_queue_destroy(&em->bullet_pool);

    for (int i = 0; i < em->active_bullets.count; ++i)
    {
        bullet_destroy((bullet_t*)aiv_list_at(&em->active_bullets, i));
    }
    aiv_list_destroy(&em->active_bullets);
    em->shoot_offset = (Vector2){0};
    em->bullet_pool_size = 0;
    em->shoot_cooldown = 0;
    em->shoot_timer = 0;
}