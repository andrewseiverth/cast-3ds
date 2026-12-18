#pragma once
#include <citro2d.h>

// Keep these in the SAME ORDER as the lines in gfx/sprites.t3s
enum class Img : size_t { forwardRow1, forwardRow2, forwardRow3, forwardRow4, reverseRow1, reverseRow2, reverseRow3, reverseRow4, forwardHook1, forwardHook2, forwardHook3, forwardHook4, forwardHook5, forwardHook6, reverseHook1, reverseHook2, reverseHook3, reverseHook4, reverseHook5, reverseHook6, Count};
// Same order as gfx/backgrounds.t3s
enum class Bg : size_t { foreground, midground, background, farBackground, Count };

namespace Assets {
    bool load();      // call once at startup; returns false on failure
    void unload();    // call once at exit
    C2D_Image image(Img id);
    C2D_Image background(Bg id);
    void makeSprite(C2D_Sprite& sprite, Img id);
}