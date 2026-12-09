#include "raylib.h"
#include "player.h"
#include "enemies.h"
#include "background.h"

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

    player_t player;
    player_init(&player);

    background_t bg;
    background_init(&bg);

    enemy_manager_t em;
    enemy_manager_init(&em);

    bool key_pressed = false;

    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        player_input(&player);

        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        player_update(&player);
        enemy_manager_update(&em);
        background_update(&bg);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLACK);

            background_draw(&bg);
            enemy_manager_draw(&em);
            player_draw(&player);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    player_destroy(&player);
    enemy_manager_destroy(&em);
    background_destroy(&bg);
    //--------------------------------------------------------------------------------------

    return 0;
}