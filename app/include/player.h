#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "aiv_list.h"
#include "aiv_queue.h"
#include "collision.h"
#include <stdbool.h>

typedef struct
{
    // Transform
    Vector2 pos;

    // Vars
    int lives;
    float current_energy;
    float max_energy;
    int score;
    bool invincible;
    float invincibility_duration;
    float invincibility_timer;

    // Sprite
    Texture2D tex;
    Vector2 pivot;
    Rectangle frame;
    Color tint;

    // Animation
    int fps;
    float frame_duration;
    int current_frame;
    int frame_count;
    float timer;

    // Movement
    Vector2 dir;
    float speed;

    // Shoot
    // Texture2D bullet_tex;
    // Vector2 shoot_offset;
    // aiv_list_t active_bullets;
    // aiv_queue_t bullet_pool;
    // int bullet_pool_size;
    // bool can_shoot;
    // bool shoot_pressed;
    // float shoot_cooldown;
    // float shoot_timer;

    // Collision
    collider_t coll;
} player_t;

void player_init(player_t* p);

void player_input(player_t* p);

void player_update(player_t* p, collision_manager_t* cm);

void player_draw(player_t* p);

void player_destroy(player_t* p, collision_manager_t* cm);

#endif // PLAYER_H