#pragma once
#include <citro2d.h>

// Keep these in the SAME ORDER as the lines in gfx/sprites.t3s
enum class Img : size_t { DisplayMessage, Count };

namespace Assets
{
    bool load(void);
    bool unload(void);
    void drawImage(Img id, int x, int y);

    bool loadFish(void);
    bool unloadFish(void);
    void drawFish(int fishNum, int x, int y);
};