#include "audio.h"
#include <citro2d.h>
#include "menu.h"
#include "menuButton.h"
#include "constants.h"
#include <unistd.h>

Menu::Menu(C3D_RenderTarget *topScreen, C3D_RenderTarget *bottomScreen)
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

    top = topScreen;
    bottom = bottomScreen;
}

Menu::~Menu()
{
    if (sprites) 
        C2D_SpriteSheetFree(sprites);
}

bool Menu::run(void)
{
    // Force a fresh texture binding if a sheet address was reused.
    C2D_Prepare();

    Audio::play(Audio::Track::MenuMusic);

    while (aptMainLoop())
    {
        showMain(); // draw main menu

        hidScanInput();
        
        Audio::update();

        if (playButton.clicked())
        {
            Audio::play(Audio::Track::ButtonClick);
            return true;
        }
        else if (statsButton.clicked())
        {
            Audio::play(Audio::Track::ButtonClick);
            // open statistics
        }
        else if (controlsButton.clicked())
        {
            Audio::play(Audio::Track::ButtonClick);
            // open instructions
            showInstructions();
        }
        else if (creditsButton.clicked())
        {
            Audio::play(Audio::Track::ButtonClick);
            // open credits
            showCredits();
        }
        else if (quitButton.clicked())
        {
            Audio::play(Audio::Track::ButtonClick);
            return false;
        }
    }

    // default, should never get here
    return false;
}

// draws main menu (backgrounds, logo, buttons)
void Menu::showMain(void)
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
}

void Menu::showStats()
{
    return;
}

void Menu::showInstructions()
{
    // Keep both screens in Citro2D's framebuffer format throughout the menu.
    C2D_TextBuf buffer = C2D_TextBufNew(180);
    if (!buffer) return;

    C2D_Text title, instructions;
    C2D_TextParse(&title, buffer, "Instructions");
    C2D_TextParse(&instructions, buffer,
        "1. Move left and right with D-Pad or Circle Pad\n"
        "2. Cast your rod with A.\n"
        "3. Press A at the appropriate time when the mini-game appears to reel in your rod.");

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(top, C2D_Color32(0, 0, 0, 255));
    C2D_SceneBegin(top);
    C2D_DrawText(&title, C2D_AlignCenter | C2D_WithColor,
                 TOP_WIDTH / 2, 4, 0, 1.2f, 1.2f, HEX_TO_C2D(WHITE));
    C2D_DrawText(&instructions, C2D_AlignLeft | C2D_WithColor | C2D_WordWrap,
                 margin, 44, 0, 0.8f, 0.8f, HEX_TO_C2D(WHITE), TOP_WIDTH - 2 * margin);

    C3D_FrameEnd(0);

    C2D_TextBufDelete(buffer);
    waitBack();
}

void Menu::showCredits()
{
    // Keep both screens in Citro2D's framebuffer format throughout the menu.
    C2D_TextBuf buffer = C2D_TextBufNew(512);
    if (!buffer) return;

    C2D_Text title, credits;
    C2D_TextParse(&title, buffer, "Credits");
    C2D_TextParse(&credits, buffer,
        "- Port of Cast, a final project for Fundamentals of Engineering for Honors I at The Ohio State University for Nintendo 3DS.\n"
        "- Originally created by Andrew Seiverth and Preston Duncan\n"
        "- Ported to Nintendo 3DS by Andrew Seiverth\n\n"
        "- Disclosure: AI Tools such as Gemini and retrodiffusion.ai assisted in the creation of art for this game.\n"
        "- Sound Effects and Music are from EpidemicSound\n\n"
        "A full list of credits can be found on the project page.\n");

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(top, C2D_Color32(0, 0, 0, 255));
    C2D_SceneBegin(top);
    C2D_DrawText(&title, C2D_AlignCenter | C2D_WithColor,
                 TOP_WIDTH / 2, 4, 0, 1.2f, 1.2f, HEX_TO_C2D(WHITE));
    C2D_DrawText(&credits, C2D_AlignLeft | C2D_WithColor | C2D_WordWrap,
                 margin, 44, 0, 0.5f, 0.5f, HEX_TO_C2D(WHITE), TOP_WIDTH - 2 * margin);

    C3D_FrameEnd(0);

    C2D_TextBufDelete(buffer);
    waitBack();
    return;
}

// Call after submitting the top screen. This owns the bottom screen.
void Menu::waitBack()
{
    C2D_TextBuf buffer = C2D_TextBufNew(32);
    if (buffer)
    {
        C2D_Text prompt;
        C2D_TextParse(&prompt, buffer, "Tap or Press B to exit.");

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TargetClear(bottom, C2D_Color32(0, 0, 0, 255));
        C2D_SceneBegin(bottom);
        C2D_DrawText(&prompt, C2D_AlignCenter | C2D_WithColor, BOTTOM_WIDTH / 2, 200, 0, 0.65f, 0.65f, C2D_Color32(255, 255, 255, 255));
        C3D_FrameEnd(0);
        C2D_TextBufDelete(buffer);
    }

    while (aptMainLoop())
    {
        Audio::update();
        gspWaitForVBlank();
        hidScanInput();
        if (hidKeysDown() & (KEY_TOUCH | KEY_B))
        {
            Audio::play(Audio::Track::ButtonClick);
            return;
        }
    }
}
