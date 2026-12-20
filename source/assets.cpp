#include "assets.h"
#include <citro2d.h>
#include "constants.h"

static C2D_SpriteSheet images = nullptr;
static C2D_SpriteSheet fishPics = nullptr;

bool Assets::load()
{
    images = C2D_SpriteSheetLoad("romfs:/gfx/other.t3x");

    return images && C2D_SpriteSheetCount(images) == (size_t)Img::Count;
}

bool Assets::unload()
{
    if (images) 
    {
        C2D_SpriteSheetFree(images);
        images = nullptr;
        return true;
    }
    
    return false;
}

void Assets::drawImage(Img id, int x, int y)
{
    C2D_DrawImageAt(C2D_SpriteSheetGetImage(images, (size_t)id), x, y, 0.0f);
    return;
}

bool Assets::loadFish()
{
    fishPics = C2D_SpriteSheetLoad("romfs:/gfx/fish.t3x");

    return fishPics && C2D_SpriteSheetCount(fishPics) == numFish;
}

bool Assets::unloadFish()
{
    if (fishPics) 
    {
        C2D_SpriteSheetFree(fishPics);
        fishPics = nullptr;
        return true;
    }
    
    return false;
}

void Assets::drawFish(int id, int x, int y)
{
    C2D_DrawImageAt(C2D_SpriteSheetGetImage(fishPics, id), x, y, 0.0f);
    return;
}