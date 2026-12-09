#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "player.h"

typedef struct
{
    // Transform
    Vector2 pos;

    // Vars
    int lives;
    float energy;
    int score;

    // Sprite
    Texture2D bg_tex;
    Texture2D life_tex;
} ui_t;

void ui_init(ui_t* ui);

void ui_update(ui_t* ui, player_t* p);

void ui_draw(ui_t* ui);

void ui_destroy(ui_t* ui);

#endif // UI_H