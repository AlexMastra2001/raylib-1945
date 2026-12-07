#include "raylib.h"
#include "player.h"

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

    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        player_input(&player);

        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        player_update(&player);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLACK);

            player_draw(&player);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    player_destroy(&player);
    //--------------------------------------------------------------------------------------

    return 0;
}