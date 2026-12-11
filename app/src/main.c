#include "raylib.h"
#include "player.h"
#include "enemies.h"
#include "background.h"
#include "collision.h"
#include "ui.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 640;
    const int screenHeight = 480;

    InitWindow(screenWidth, screenHeight, "1945");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second

    const char* appDir = GetApplicationDirectory();
    ChangeDirectory(appDir);

    collision_manager_t cm;
    collision_manager_init(&cm);

    player_t player;
    player_init(&player, &cm);

    background_t bg;
    background_init(&bg);

    enemy_manager_t em;
    enemy_manager_init(&em, &cm);

    ui_t ui;
    ui_init(&ui);

    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose() /*&& player.lives > 0*/)    // Detect window close button or ESC key
    {
        player_input(&player);

        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        player_update(&player);
        ui_update(&ui, &player);
        enemy_manager_update(&em, &player);
        background_update(&bg);
        collision_manager_update(&cm);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLACK);

            background_draw(&bg);
            enemy_manager_draw(&em);
            player_draw(&player);
            ui_draw(&ui);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow(); // Close window and OpenGL context

    enemy_manager_destroy(&em, &cm);
    background_destroy(&bg);

    player_destroy(&player, &cm);
    
    collision_manager_destroy(&cm);
    ui_destroy(&ui);
    //--------------------------------------------------------------------------------------

    return 0;
}