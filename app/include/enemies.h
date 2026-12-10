#ifndef ENEMIES_H
#define ENEMIES_H

#include "raylib.h"
#include "aiv_queue.h"
#include "aiv_list.h"
#include "collision.h"
#include <stdbool.h>

#define NUM_ENEMY_TEX 3

typedef struct
{
    bool active;

    // Transform
    Vector2 pos;

    // Sprite
    Texture2D tex;
    Vector2 pivot;
    Rectangle frame;

    // Animation
    int fps;
    float frame_duration;
    int current_frame;
    int frame_count;
    float timer;

    // Movement
    float speed;

    // Collision
    collider_t coll;
} enemy_t;

typedef struct
{
    // list of active
    aiv_list_t active;
    // pool of inactive
    aiv_queue_t pool;
    int pool_size;

    // Spawn
    float next_spawn;
    float timer;

    // Texture
    Texture2D en_texs[NUM_ENEMY_TEX];

    // Shoot
    Texture2D bullet_tex;
    aiv_list_t active_bullets;
    aiv_queue_t bullet_pool;
    int bullet_pool_size;
    Vector2 shoot_offset;
    float shoot_cooldown;
    float shoot_timer;
} enemy_manager_t;

void enemy_init(enemy_t* e);

void enemy_update(enemy_t* e);

void enemy_draw(enemy_t* e);

void enemy_destroy(enemy_t* e);

void enemy_manager_init(enemy_manager_t* em);

void enemy_manager_update(enemy_manager_t* em, collision_manager_t* cm);

void enemy_manager_draw(enemy_manager_t* em);

void enemy_manager_destroy(enemy_manager_t* em, collision_manager_t* cm);

#endif // ENEMIES_H