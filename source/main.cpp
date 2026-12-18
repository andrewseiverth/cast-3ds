#include "assets.h"
#include "background.h"
#include "constants.h"
#include <3ds.h>
#include <citro2d.h>
#include <cstdlib>
#include <time.h>
#include "character.h"

// prototypes
void handleMovement(u32 kHeld, Character *player);

int main() {
    // Init services
    romfsInit();
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();
    consoleInit(GFX_BOTTOM, NULL);

    C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    // Create the player sprite
    Character player(TOP_WIDTH/2, 160); // create character and put it mid-screen

    if (!Assets::load() && player.loaded) 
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

    while (aptMainLoop()) 
    {
        hidScanInput();
        u32 kDown = hidKeysDown();
        u32 kHeld = hidKeysHeld();

        if (kDown & KEY_START) break;   // return to the Homebrew Launcher

        // D-Pad moves it, L/R rotates it
        // TODO: movement to seperate function
        // handle animations
        // handle movement to borders
        handleMovement(kHeld, &player);

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TargetClear(top, C2D_Color32(20, 20, 40, 255));
        C2D_SceneBegin(top);
        Background::Draw();
        player.Draw();
        C3D_FrameEnd(0);
    }

    // Close stuff out before the game closes
    Assets::unload();
    player.free();
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    romfsExit();
    return 0;
}

void handleMovement(u32 kHeld, Character *player) 
{
    if (kHeld & KEY_RIGHT) 
    {
        if (player->isCentered() && Background::canMoveRight()) {
            Background::moveRight();
            player->nextImageRight();
        } 
        else if (player->canMoveRight()) 
        {
            player->moveRight();
            player->nextImageRight();
        }
    } 
    else if (kHeld & KEY_LEFT) 
    {
        if (player->isCentered() && Background::canMoveLeft()) {
            Background::moveLeft();
            player->nextImageLeft();
        } 
        else if (player->canMoveLeft()) 
        {
            player->moveLeft();
            player->nextImageLeft();
        }
    }
}