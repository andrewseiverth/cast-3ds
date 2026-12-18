#include "assets.h"
#include <citro2d.h>

static C2D_SpriteSheet sprites = nullptr;
static C2D_SpriteSheet backgrounds = nullptr;

// load the images
bool Assets::load(void)
{
    sprites = C2D_SpriteSheetLoad("romfs:/gfx/sprites.t3x");
    backgrounds = C2D_SpriteSheetLoad("romfs:/gfx/backgrounds.t3x");

    if (!(sprites)) 
        return false;

    if (!(backgrounds)) 
        return false;

    // Catches a mismatch between the enums and the .t3s files
    return (C2D_SpriteSheetCount(sprites) == (size_t)Img::Count &&
           C2D_SpriteSheetCount(backgrounds) == (size_t)Bg::Count);
}

void Assets::unload() {
    if (sprites) 
        C2D_SpriteSheetFree(sprites);
    if (backgrounds) 
        C2D_SpriteSheetFree(backgrounds);
}

C2D_Image Assets::image(Img id) {
    return C2D_SpriteSheetGetImage(sprites, (size_t)id);
}

C2D_Image Assets::background(Bg id) {
    return C2D_SpriteSheetGetImage(backgrounds, (size_t)id);
}

void Assets::makeSprite(C2D_Sprite& sprite, Img id) {
    C2D_SpriteFromSheet(&sprite, sprites, (size_t)id);
    C2D_SpriteSetCenter(&sprite, 0.5f, 0.5f); // pivot = middle of the image
}
