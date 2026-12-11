#include "enemies.h"
#include "bullet.h"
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
    e->coll.active = false;
    e->coll.bounds = (Rectangle){e->pos.x, e->pos.y, e->frame.width, e->frame.height};
    e->coll.layer = ENEMY;
    e->coll.mask = 0;
    e->coll.mask |= (PLAYER | PLAYER_BULLET);
    e->coll.collided = false;
}

void enemy_update(enemy_t* e)
{
    if (!e->active) return;
    if (e->coll.collided)
    {
        e->active = false;
        e->coll.active = false;
        return;
    }

    // Movement
    float scale_factor = e->speed * GetFrameTime();
    e->pos = Vector2Add(e->pos, Vector2Scale((Vector2){0, 1}, scale_factor));
    
    // Deactivate if out of screen
    if (e->pos.y - e->pivot.y >= (GetScreenHeight() - 76))
    {
        e->active = false;
        e->coll.active = false;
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

    e->coll.bounds.x = e->pos.x - e->pivot.x;
    e->coll.bounds.y = e->pos.y - e->pivot.y;
}

void enemy_draw(enemy_t* e)
{
    if (!e->active) return;
    DrawTextureRec(e->tex, e->frame, Vector2Subtract(e->pos, e->pivot), WHITE);
    // draw collider
    // DrawRectangleLines(e->coll.bounds.x, e->coll.bounds.y, e->coll.bounds.width, e->coll.bounds.height, LIME);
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
    e->coll.active = false;
    e->coll.bounds = (Rectangle){0};
    e->coll.layer = 0;
    e->coll.mask = 0;
    e->coll.collided = false;
}

void enemy_manager_init(enemy_manager_t* em, collision_manager_t* cm)
{
    // Enemies
    char tex_path[40];
    for (int i = 0; i < NUM_ENEMY_TEX; ++i)
    {
        snprintf(tex_path, sizeof(tex_path), "resources/enemy/enemy%d_strip3.png", i + 1);
        em->en_texs[i] = LoadTexture(tex_path);
    }

    aiv_list_init(&em->enemies);
    em->num_enemies = 15;
    for (int i = 0; i < em->num_enemies; ++i)
    {
        enemy_t* e = (enemy_t*)malloc(sizeof(enemy_t));
        enemy_init(e);
        aiv_list_add(&em->enemies, e);
        collision_manager_sub(cm, &e->coll);
    }

    // Spawn
    em->next_spawn = 1.5f + (rand() / RAND_MAX) * 3.5f;
    em->timer = 0;

    // Bullets
    em->bullet_tex = LoadTexture("resources/enemy/enemybullet1.png");
    
    aiv_list_init(&em->bullets);
    em->num_bullets = 20;
    for (int i = 0; i < em->num_bullets; ++i)
    {
        bullet_t* b = (bullet_t*)malloc(sizeof(bullet_t));
        bullet_init(b);
        b->tex = em->bullet_tex;
        b->dir = (Vector2){0, 1};
        b->coll.layer = ENEMY_BULLET;
        b->coll.mask |= (PLAYER | PLAYER_BULLET);
        aiv_list_add(&em->bullets, b);
        collision_manager_sub(cm, &b->coll);
    }

    // Shoot
    em->shoot_offset = (Vector2){0, 16};
    em->shoot_cooldown = 0.7f + (rand() / RAND_MAX) * 1.7f;
    em->shoot_timer = 0;
}

void enemy_manager_update(enemy_manager_t* em, player_t* p)
{
    // count active enemies
    int* active_en_indexes = (int*)malloc(em->num_enemies * sizeof(int));
    int active_ctr = 0;
    for (int i = 0; i < em->enemies.count; ++i)
    {
        enemy_t* e = (enemy_t*)aiv_list_at(&em->enemies, i);
        if (e->active)
        {
            if (e->coll.collided) p->score += 100;
            active_en_indexes[active_ctr++] = i;
        }
    }

    // try spawn enemy if spawn timer ended
    em->timer += GetFrameTime();
    if (em->timer >= em->next_spawn)
    {
        for (int i = 0; i < em->enemies.count; ++i)
        {
            enemy_t* e = (enemy_t*)aiv_list_at(&em->enemies, i);
            if (!e->active)
            {
                em->next_spawn = 1.5f + (rand() / RAND_MAX) * 3.5f;
                em->timer = 0;
                e->pos = (Vector2){GetRandomValue(30, 610), GetRandomValue(-80, -30)};
                e->active = true;
                e->coll.active = true;
                e->coll.collided = false;
                e->tex = em->en_texs[GetRandomValue(0, NUM_ENEMY_TEX - 1)];
                break;
            }
        }
    }

    // try shoot bullet if shoot timer ended
    em->shoot_timer += GetFrameTime();
    if (active_ctr > 0 && em->shoot_timer >= em->shoot_cooldown)
    {
        for (int i = 0; i < em->bullets.count; ++i)
        {
            bullet_t* b = (bullet_t*)aiv_list_at(&em->bullets, i);
            if (!b->active)
            {
                em->shoot_cooldown = 0.7f + (rand() / RAND_MAX) * 1.7f;
                em->shoot_timer = 0;
                b->pos = Vector2Add(((enemy_t*)aiv_list_at(&em->enemies, active_en_indexes[GetRandomValue(0, active_ctr - 1)]))->pos, em->shoot_offset);
                b->active = true;
                b->coll.active = true;
                b->coll.collided = false;
                break;
            }
        }
    }

    free(active_en_indexes);

    // update enemies
    for (int i = 0; i < em->enemies.count; ++i)
    {
        enemy_update((enemy_t*)aiv_list_at(&em->enemies, i));
    }

    // update bullets
    for (int i = 0; i < em->bullets.count; ++i)
    {
        bullet_update((bullet_t*)aiv_list_at(&em->bullets, i));
    }
}

void enemy_manager_draw(enemy_manager_t* em)
{
    // draw enemies
    for (int i = 0; i < em->enemies.count; ++i)
    {
        enemy_draw((enemy_t*)aiv_list_at(&em->enemies, i));
    }

    // draw bullets
    for (int i = 0; i < em->bullets.count; ++i)
    {
        bullet_draw((bullet_t*)aiv_list_at(&em->bullets, i));
    }
}

void enemy_manager_destroy(enemy_manager_t* em, collision_manager_t* cm)
{
    // Enemies
    for (int i = 0; i < NUM_ENEMY_TEX; ++i)
    {
        UnloadTexture(em->en_texs[i]);
    }
    for (int i = 0; i < em->enemies.count; ++i)
    {
        enemy_t* e = (enemy_t*)aiv_list_at(&em->enemies, i);
        collision_manager_unsub(cm, &e->coll);
        enemy_destroy(e);
        free(e);
    }
    aiv_list_destroy(&em->enemies);
    em->num_enemies = 0;

    // Spawn
    em->next_spawn = 0;
    em->timer = 0;

    // Bullets
    UnloadTexture(em->bullet_tex);
    for (int i = 0; i < em->bullets.count; ++i)
    {
        bullet_t* b = (bullet_t*)aiv_list_at(&em->bullets, i);
        collision_manager_unsub(cm, &b->coll);
        bullet_destroy(b);
        free(b);
    }
    aiv_list_destroy(&em->bullets);
    em->num_bullets = 0;

    // Shoot
    em->shoot_offset = (Vector2){0};
    em->shoot_cooldown = 0;
    em->shoot_timer = 0;
}