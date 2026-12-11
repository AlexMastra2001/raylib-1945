#include "player.h"
#include "raymath.h"
#include "bullet.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void player_init(player_t* p, collision_manager_t* cm)
{
    // Transform
    p->pos = (Vector2){320, 430 - 76};

    // Vars
    p->score = 0;
    p->lives = 3;
    p->max_energy = 100;
    p->current_energy = p->max_energy;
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

    // Bullets
    p->bullet_tex = LoadTexture("resources/player/bullet.png");
    
    aiv_list_init(&p->bullets);
    p->num_bullets = 15;
    for (int i = 0; i < p->num_bullets; ++i)
    {
        bullet_t* b = (bullet_t*)malloc(sizeof(bullet_t));
        bullet_init(b);
        b->tex = p->bullet_tex;
        b->coll.layer = PLAYER_BULLET;
        b->coll.mask |= (ENEMY | ENEMY_BULLET);
        aiv_list_add(&p->bullets, b);
        collision_manager_sub(cm, &b->coll);
    }

    // Shoot
    p->can_shoot = true;
    p->shoot_pressed = false;
    p->shoot_cooldown = 0.3f;
    p->shoot_timer = 0;

    // Collision
    p->coll.active = true;
    p->coll.bounds = (Rectangle){p->pos.x, p->pos.y, p->frame.width, p->frame.height};
    p->coll.layer = PLAYER;
    p->coll.mask = 0;
    p->coll.mask |= (ENEMY | ENEMY_BULLET);
    p->coll.collided = false;
    collision_manager_sub(cm, &p->coll);
}

void player_input(player_t* p)
{
    p->dir = (Vector2){0};
    p->shoot_pressed = false;
    if (!p->coll.active) return;

    if(IsKeyDown(KEY_UP)) p->dir = Vector2Add(p->dir, (Vector2){0, -1});
    if(IsKeyDown(KEY_DOWN)) p->dir = Vector2Add(p->dir, (Vector2){0, 1});
    if(IsKeyDown(KEY_LEFT)) p->dir = Vector2Add(p->dir, (Vector2){-1, 0});
    if(IsKeyDown(KEY_RIGHT)) p->dir = Vector2Add(p->dir, (Vector2){1, 0});

    p->dir = Vector2Normalize(p->dir);
    
    // Shoot
    p->shoot_pressed = (bool)IsKeyDown(KEY_Z);
}

void player_update(player_t* p)
{
    if (!p->coll.active)
    {
        p->invincibility_timer += GetFrameTime();
        float alpha_delta = 255 * 2 * GetFrameTime();
        p->tint.a = (int)(p->invincibility_timer / 1.5f) % 2 == 0 ? p->tint.a - alpha_delta : p->tint.a + alpha_delta;
        if (p->invincibility_timer >= p->invincibility_duration)
        {
            p->coll.active = true;
            p->coll.collided = false;
            p->invincibility_timer = 0;
            p->tint = WHITE;
        }
    }
    else if (p->coll.collided)
    {
        p->coll.active = false;
        p->current_energy -= 20;
        if (p->current_energy <= 0)
        {
            p->lives--;
            p->current_energy = p->max_energy;
        }
    }

    // Movement
    float scale_factor = p->speed * GetFrameTime();
    p->pos = Vector2Add(p->pos, Vector2Scale(p->dir, scale_factor));

    // Keep inside screen
    Vector2 delta;
    delta.x = fmin(GetScreenWidth() - (p->pos.x + p->pivot.x), fmax(-(p->pos.x - p->pivot.x), 0));
    delta.y = fmin(GetScreenHeight() - 76 - (p->pos.y + p->pivot.y), fmax(-(p->pos.y - p->pivot.y), 0));
    p->pos = Vector2Add(p->pos, delta);

    // Shoot
    if (p->can_shoot && p->shoot_pressed)
    {
        p->can_shoot = false;
        for (int i = 0; i < p->bullets.count; ++i)
        {
            bullet_t* b = (bullet_t*)aiv_list_at(&p->bullets, i);
            if (!b->active)
            {
                b->pos = p->pos;
                b->pos.y -= p->frame.height * 0.5f;
                b->active = true;
                b->coll.active = true;
                b->coll.collided = false;
                break;
            }
        }
    }
    else if (!p->can_shoot)
    {
        p->shoot_timer += GetFrameTime();
        if (p->shoot_timer >= p->shoot_cooldown)
        {
            p->can_shoot = true;
            p->shoot_timer = 0;
        }
    }

    // Animation
    p->timer += GetFrameTime();
    if (p->timer > p->frame_duration)
    {
        p->timer = 0;
        p->current_frame = ++p->current_frame % p->frame_count;
        p->frame.x = p->frame.width * p->current_frame;
    }

    // update bullets
    for (int i = 0; i < p->bullets.count; ++i)
    {
        bullet_update((bullet_t*)aiv_list_at(&p->bullets, i));
    }

    p->coll.bounds.x = p->pos.x - p->pivot.x;
    p->coll.bounds.y = p->pos.y - p->pivot.y;
}

void player_draw(player_t* p)
{
    DrawTextureRec(p->tex, p->frame, Vector2Subtract(p->pos, p->pivot), p->tint);
    // draw collider
    // DrawRectangleLines(p->coll.bounds.x, p->coll.bounds.y, p->coll.bounds.width, p->coll.bounds.height, LIME);

    // draw bullets
    for (int i = 0; i < p->bullets.count; ++i)
    {
        bullet_draw((bullet_t*)aiv_list_at(&p->bullets, i));
    }
}

void player_destroy(player_t* p, collision_manager_t* cm)
{
    // Transform
    p->pos = (Vector2){0};

    // Vars
    p->score = 0;
    p->lives = 0;
    p->max_energy = 0;
    p->current_energy = 0;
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
    
    // Bullets
    UnloadTexture(p->bullet_tex);
    for (int i = 0; i < p->bullets.count; ++i)
    {
        bullet_t* b = (bullet_t*)aiv_list_at(&p->bullets, i);
        collision_manager_unsub(cm, &b->coll);
        bullet_destroy(b);
        free(b);
    }
    aiv_list_destroy(&p->bullets);
    p->num_bullets = 0;
            
    // Shoot
    p->can_shoot = false;
    p->shoot_pressed = false;
    p->shoot_cooldown = 0;
    p->shoot_timer = 0;

    // Collision
    p->coll.active = false;
    p->coll.bounds = (Rectangle){0};
    p->coll.layer = 0;
    p->coll.mask = 0;
    p->coll.collided = false;

    collision_manager_unsub(cm, &p->coll);
}