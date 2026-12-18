#include "background.h"
#include "constants.h"
#include <3ds.h>
#include <citro2d.h>
#include <cstdlib>
#include "character.h"
#include "menu.h"

// prototypes
void handleMovement(u32 kHeld, Character *player, Background *landscape);

int main() {
    // Init services
    romfsInit();
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();
    //consoleInit(GFX_BOTTOM, NULL);

    C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    C3D_RenderTarget* bottom = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

    Menu mainMenu;

    while (aptMainLoop() && mainMenu.run(top, bottom))
    {
        // Create the player sprite
        Character player(TOP_WIDTH/2, 160); // create character and put it mid-screen
        Background landscape;
        if (!landscape.loaded || !player.loaded) 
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

            handleMovement(kHeld, &player, &landscape);

            C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
            C2D_TargetClear(top, C2D_Color32(20, 20, 40, 255));
            C2D_SceneBegin(top);
            landscape.Draw();
            player.Draw();
            C2D_TargetClear(bottom, C2D_Color32(0, 0, 0, 255));
            C2D_SceneBegin(bottom);
            C3D_FrameEnd(0);
        } 
        break;
    }

    // Close stuff out before the game closes
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    romfsExit();
    return 0;
}

void handleMovement(u32 kHeld, Character *player, Background *landscape) 
{
    if (kHeld & KEY_RIGHT) 
    {
        if (player->isCentered() && landscape->canMoveRight()) {
            landscape->moveRight();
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
        if (player->isCentered() && landscape->canMoveLeft()) {
            landscape->moveLeft();
            player->nextImageLeft();
        } 
        else if (player->canMoveLeft()) 
        {
            player->moveLeft();
            player->nextImageLeft();
        }
    }
}