#include "player.h"
#include <math.h>
#include "raymath.h"
#include "bullet.h"
#include <stdio.h>

void player_init(player_t* p)
{
    // Transform
    p->pos = (Vector2){320, 430 - 76};

    // Vars
    p->lives = 3;
    p->max_energy = 100;
    p->current_energy = p->max_energy;
    p->score = 0;
    p->invincible = false;
    p->invincibility_duration = 3.0f;
    p->invincibility_timer = 0;

    // Sprite
    p->tex = LoadTexture("resources/player/myplane_strip3.png");
    p->frame = (Rectangle){0, 0, 65, 65};
    p->pivot = (Vector2){p->frame.width * 0.5f, p->frame.height * 0.5f};
    p->tint = WHITE;

    // Animation
    p->fps = 12;
    p->frame_duration = 1.0f / p->fps;
    p->current_frame = 0;
    p->frame_count = 3;
    p->timer = 0;

    // Movement
    p->dir = (Vector2){0};
    p->speed = 150.0f;

    // Shoot
    // p->bullet_tex = LoadTexture("resources/player/bullet.png");
    // p->shoot_offset = (Vector2){0, -p->pivot.y};
    // aiv_list_init(&p->active_bullets);
    // aiv_queue_init(&p->bullet_pool, sizeof(bullet_t));
    // p->bullet_pool_size = 20;
    // // populate pool
    // for (int i = 0; i < p->bullet_pool_size; ++i)
    // {
    //     bullet_t b;
    //     bullet_init(&b);
    //     b.tex = p->bullet_tex;
    //     b.coll.layer = PLAYER_BULLET;
    //     b.coll.mask |= (ENEMY | ENEMY_BULLET);
    //     aiv_queue_enqueue(&p->bullet_pool, &b);
    // }
    // p->can_shoot = true;
    // p->shoot_pressed = false;
    // p->shoot_cooldown = 0.3f;
    // p->shoot_timer = 0;

    // Collision
    p->coll.bounds = (Rectangle){p->pos.x, p->pos.y, p->frame.width, p->frame.height};
    p->coll.layer = PLAYER;
    p->coll.mask |= (ENEMY | ENEMY_BULLET);
    p->coll.collided = false;
}

void player_input(player_t* p)
{
    p->dir = (Vector2){0};
    if (p->invincible) return;

    if(IsKeyDown(KEY_UP)) p->dir = Vector2Add(p->dir, (Vector2){0, -1});
    if(IsKeyDown(KEY_DOWN)) p->dir = Vector2Add(p->dir, (Vector2){0, 1});
    if(IsKeyDown(KEY_LEFT)) p->dir = Vector2Add(p->dir, (Vector2){-1, 0});
    if(IsKeyDown(KEY_RIGHT)) p->dir = Vector2Add(p->dir, (Vector2){1, 0});

    p->dir = Vector2Normalize(p->dir);
    
    // Shoot
    // p->shoot_pressed = (bool)IsKeyDown(KEY_Z);
}

void player_update(player_t* p, collision_manager_t* cm)
{
    if (p->invincible)
    {
        p->invincibility_timer += GetFrameTime();
        float alpha_delta = 255 * 2 * GetFrameTime();
        p->tint.a = (int)(p->invincibility_timer / 1.5f) % 2 == 0 ? p->tint.a - alpha_delta : p->tint.a + alpha_delta;
        if (p->invincibility_timer >= p->invincibility_duration)
        {
            p->invincible = false;
            p->coll.collided = false;
            p->invincibility_timer = 0;
            p->tint = WHITE;
            collision_manager_sub(cm, &p->coll);
        }
    }
    else if (p->coll.collided)
    {
        p->invincible = true;
        collision_manager_unsub(cm, &p->coll);
        p->current_energy -= 20;
        if (p->current_energy <= 0)
        {
            p->lives--;
            p->current_energy = p->max_energy;
        }
    }

    // remove inactive bullets from list
    // aiv_list_node_t* current = p->active_bullets.head;
    // while (current != NULL)
    // {
    //     bullet_t* b = (bullet_t*)current->data;
    //     if (!b->active)
    //     {
    //         aiv_list_remove(&p->active_bullets, b);
    //         aiv_queue_enqueue(&p->bullet_pool, b);
    //         collision_manager_unsub(cm, &b->coll);
    //     }
    //     current = current->next;
    // }

    // Movement
    float scale_factor = p->speed * GetFrameTime();
    p->pos = Vector2Add(p->pos, Vector2Scale(p->dir, scale_factor));

    // Keep inside screen
    Vector2 delta;
    delta.x = fmin(GetScreenWidth() - (p->pos.x + p->pivot.x), fmax(-(p->pos.x - p->pivot.x), 0));
    delta.y = fmin(GetScreenHeight() - 76 - (p->pos.y + p->pivot.y), fmax(-(p->pos.y - p->pivot.y), 0));
    p->pos = Vector2Add(p->pos, delta);

    // Shoot
    // if (p->can_shoot && p->shoot_pressed)
    // {
    //     p->can_shoot = false;
    //     if (!aiv_queue_is_empty(&p->bullet_pool))
    //     {
    //         bullet_t* b = (bullet_t*)aiv_queue_dequeue(&p->bullet_pool);
    //         b->pos = Vector2Add(p->pos, p->shoot_offset);
    //         b->active = true;
    //         b->coll.collided = false;
    //         aiv_list_add(&p->active_bullets, b);
    //         collision_manager_sub(cm, &b->coll);
    //     }
    // }
    // else if (!p->can_shoot)
    // {
    //     p->shoot_timer += GetFrameTime();
    //     if (p->shoot_timer >= p->shoot_cooldown)
    //     {
    //         p->can_shoot = true;
    //         p->shoot_timer = 0;
    //     }
    // }

    // Animation
    p->timer += GetFrameTime();
    if (p->timer > p->frame_duration)
    {
        p->timer = 0;
        p->current_frame = ++p->current_frame % p->frame_count;
        p->frame.x = p->frame.width * p->current_frame;
    }

    // Active bullets
    // current = p->active_bullets.head;
    // while (current != NULL)
    // {
    //     bullet_update((bullet_t*)current->data);
    //     current = current->next;
    // }

    p->coll.bounds.x = p->pos.x;
    p->coll.bounds.y = p->pos.y;
}

void player_draw(player_t* p)
{
    DrawTextureRec(p->tex, p->frame, Vector2Subtract(p->pos, p->pivot), p->tint);

    // Active bullets
    // aiv_list_node_t* current = p->active_bullets.head;
    // while (current != NULL)
    // {
    //     bullet_draw((bullet_t*)current->data);
    //     current = current->next;
    // }
}

void player_destroy(player_t* p, collision_manager_t* cm)
{
    // Transform
    p->pos = (Vector2){0};

    // Vars
    p->lives = 0;
    p->max_energy = 0;
    p->current_energy = 0;
    p->score = 0;
    p->invincible = false;
    p->invincibility_duration = 0;
    p->invincibility_timer = 0;

    // Sprite
    UnloadTexture(p->tex);
    p->frame = (Rectangle){0};
    p->pivot = (Vector2){0};
    p->tint = WHITE;

    // Animation
    p->fps = 0;
    p->frame_duration = 0;
    p->current_frame = 0;
    p->frame_count = 0;
    p->timer = 0;

    // Movement
    p->dir = (Vector2){0};
    p->speed = 0.0f;

    // Shoot
    // UnloadTexture(p->bullet_tex);
    // p->shoot_offset = (Vector2){0};
    // p->bullet_pool_size = 0;

    // while (!aiv_queue_is_empty(&p->bullet_pool))
    // {
    //     bullet_destroy((bullet_t*)aiv_queue_dequeue(&p->bullet_pool));
    // }
    // aiv_queue_destroy(&p->bullet_pool);

    // for (int i = 0; i < p->active_bullets.count; ++i)
    // {
    //     bullet_t* b = (bullet_t*)aiv_list_at(&p->active_bullets, i);
    //     collision_manager_unsub(cm, &b->coll);
    //     bullet_destroy(b);
    // }
    // aiv_list_destroy(&p->active_bullets);

    // p->can_shoot = false;
    // p->shoot_pressed = false;
    // p->shoot_cooldown = 0;
    // p->shoot_timer = 0;

    // Collision
    p->coll.bounds = (Rectangle){0};
    p->coll.layer = 0;
    p->coll.mask = 0;
    p->coll.collided = false;
}