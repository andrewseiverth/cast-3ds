#pragma once
#include <citro2d.h>
#include "menuButton.h"

class Menu
{
    public:
        Menu();
        ~Menu();
        bool run(C3D_RenderTarget* top, C3D_RenderTarget* bottom);
        bool loaded;
         
    private:
        const int buttonWidth = 188;
        int buttonStartX;
        enum class Img : size_t { background, logo, playButton, statsButton, controlsButton, creditsButton, quitButton, Count};

        C2D_SpriteSheet sprites = nullptr;
        MenuButton playButton;
        MenuButton statsButton;
        MenuButton controlsButton;
        MenuButton creditsButton;
        MenuButton quitButton;

        void showMain(void);
        void showInstructions(void);
        void showStats(void);
        void showCredits(void);
        void backButton(void);
};