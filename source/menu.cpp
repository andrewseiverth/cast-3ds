#include <citro2d.h>
#include "menu.h"
#include "menuButton.h"
#include "constants.h"
#include <unistd.h>

Menu::Menu()
{
    sprites = C2D_SpriteSheetLoad("romfs:/gfx/menu.t3x");
    loaded = sprites && C2D_SpriteSheetCount(sprites) == (size_t)Img::Count;
    if (!loaded) return;          // don't touch the sheet if it failed to load

    int x = (BOTTOM_WIDTH - buttonWidth) / 2;     // bottom screen is 320 wide
    playButton     = MenuButton(C2D_SpriteSheetGetImage(sprites, (size_t)Img::playButton),     x, 0);
    statsButton    = MenuButton(C2D_SpriteSheetGetImage(sprites, (size_t)Img::statsButton),    x, 51);
    controlsButton = MenuButton(C2D_SpriteSheetGetImage(sprites, (size_t)Img::controlsButton), x, 93);
    creditsButton  = MenuButton(C2D_SpriteSheetGetImage(sprites, (size_t)Img::creditsButton),  x, 147);
    quitButton     = MenuButton(C2D_SpriteSheetGetImage(sprites, (size_t)Img::quitButton),     x, 196);
}

Menu::~Menu()
{
    if (sprites) 
        C2D_SpriteSheetFree(sprites);
}

bool Menu::run(C3D_RenderTarget* top, C3D_RenderTarget* bottom)
{
    // Force a fresh texture binding if a sheet address was reused.
    C2D_Prepare();

    while (aptMainLoop())
    {
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

        C2D_TargetClear(top, C2D_Color32(20, 20, 40, 255));
        C2D_SceneBegin(top);
        // draw top-screen things here (400x240)
        C2D_DrawImageAt(C2D_SpriteSheetGetImage(sprites, (size_t)Img::background_top), 0, 0, 0);
        C2D_DrawImageAt(C2D_SpriteSheetGetImage(sprites, (size_t)Img::logo), 80, 40, 0, NULL, 2.0f, 2.0f);

        C2D_TargetClear(bottom, C2D_Color32(20, 20, 40, 255));
        C2D_SceneBegin(bottom);
        // draw bottom-screen things here (320x240)
        C2D_DrawImageAt(C2D_SpriteSheetGetImage(sprites, (size_t)Img::background_bottom), 0, 0, 0);
        playButton.draw();
        statsButton.draw();
        controlsButton.draw();
        creditsButton.draw();
        quitButton.draw();

        C3D_FrameEnd(0);
        
        hidScanInput();
        
        if (playButton.clicked())
        {
            return true;
        }
        else if (quitButton.clicked())
        {
            return false;
        }
    }

    // default, should never get here
    return false;
}
