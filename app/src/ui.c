#include "ui.h"
#include <stdio.h>

void ui_init(ui_t* ui)
{
    // Transform
    ui->pos = (Vector2){0, GetScreenHeight() - 76};

    // Vars
    ui->lives = 0;
    ui->energy = 0;
    ui->score = 0;

    // Sprite
    ui->bg_tex = LoadTexture("resources/ui/bottom.png");
    ui->life_tex = LoadTexture("resources/ui/life.png");
}

void ui_update(ui_t* ui, player_t* p)
{
    ui->lives = p->lives;
    ui->energy = p->current_energy / p->max_energy;
    ui->score = p->score;
}

void ui_draw(ui_t* ui)
{
    DrawTextureV(ui->bg_tex, ui->pos, WHITE);
    for (int i = 0; i < ui->lives; ++i)
    {
        DrawTexture(ui->life_tex, ui->pos.x + 13 + i * ui->life_tex.width, ui->pos.y + 10, WHITE);
    }
    DrawRectangle(ui->pos.x + 13, ui->pos.y + 46, 124 * ui->energy, 8, GREEN);
    char score[10];
    sprintf(score, "%06d", ui->score);
    DrawText(score, ui->pos.x + 230, ui->pos.y + 10, 20, WHITE);
}

void ui_destroy(ui_t* ui)
{
    // Transform
    ui->pos = (Vector2){0};

    // Vars
    ui->lives = 0;
    ui->energy = 0;
    ui->score = 0;

    // Sprite
    UnloadTexture(ui->bg_tex);
    UnloadTexture(ui->life_tex);
}