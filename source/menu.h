#pragma once
#include <citro2d.h>
#include "menuButton.h"

class Menu
{
    public:
        Menu(C3D_RenderTarget* topScreen, C3D_RenderTarget* bottomScreen);
        ~Menu();
        bool run(void);
        bool loaded;
         
    private:
        const int buttonWidth = 188;
        enum class Img : size_t { background_top, background_bottom, logo, playButton, statsButton, controlsButton, creditsButton, quitButton, Count};

        C2D_SpriteSheet sprites = nullptr;
        MenuButton playButton;
        MenuButton statsButton;
        MenuButton controlsButton;
        MenuButton creditsButton;
        MenuButton quitButton;

        C3D_RenderTarget* top;
        C3D_RenderTarget* bottom;

        const float margin = 12.0f;
        const u32 white = C2D_Color32(255, 255, 255, 255);

        void showMain(void);
        void showInstructions(void);
        void showStats(void);
        void showCredits(void);
        void waitBack();
};