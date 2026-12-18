#include "assets.h"
#include <3ds.h>
#include <citro2d.h>
#include <cstdlib>
#include <time.h>

static constexpr float TOP_WIDTH  = 400.0f;
static constexpr float TOP_HEIGHT = 240.0f;

int main() {
    // Init services
    romfsInit();
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();
    consoleInit(GFX_BOTTOM, NULL);

    C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    if (!Assets::load()) 
    {
        printf("Sheet load FAILED\n");
        printf("Press START to exit\n");
        while (aptMainLoop()) 
        {
            hidScanInput();
            if (hidKeysDown() & KEY_START) return 0;
            gfxFlushBuffers();
            gfxSwapBuffers();
            gspWaitForVBlank();
        }
        return 1;
    }
    printf("Sheet OK\n");

    // Create a sprite from image #0 in the sheet
    C2D_Sprite player;
    Assets::makeSprite(player, Img::forwardRow1);
    C2D_SpriteSetPos(&player, TOP_WIDTH / 2, TOP_HEIGHT / 2);    // put it mid-screen

    while (aptMainLoop()) 
    {
        hidScanInput();
        u32 kDown = hidKeysDown();
        u32 kHeld = hidKeysHeld();

        if (kDown & KEY_START) break;   // return to the Homebrew Launcher

        // D-Pad moves it, L/R rotates it
        if (kHeld & KEY_LEFT)  C2D_SpriteMove(&player, -2.0f, 0.0f);
        if (kHeld & KEY_RIGHT) C2D_SpriteMove(&player,  2.0f, 0.0f);
        if (kHeld & KEY_UP)    C2D_SpriteMove(&player, 0.0f, -2.0f);
        if (kHeld & KEY_DOWN)  C2D_SpriteMove(&player, 0.0f,  2.0f);
        if (kHeld & KEY_L)     C2D_SpriteRotateDegrees(&player, -2.0f);
        if (kHeld & KEY_R)     C2D_SpriteRotateDegrees(&player,  2.0f);

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TargetClear(top, C2D_Color32(20, 20, 40, 255));
        C2D_SceneBegin(top);
        C2D_DrawSprite(&player);
        C3D_FrameEnd(0);
    }

    // Close stuff out before the game closes
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    romfsExit();
    return 0;
}