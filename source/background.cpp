#include "constants.h"
#include "background.h"
#include <citro2d.h>

/**
 * Perceptually move the character right by moving the background to the left.
 * Moves different layers of background at different speeds to achieve parallax effect.
 * @author P.Duncan
 */

Background::Background()
{
    backgrounds = C2D_SpriteSheetLoad("romfs:/gfx/backgrounds.t3x");

    if (!(backgrounds)) 
        loaded = false;
    else
        loaded = C2D_SpriteSheetCount(backgrounds) == (size_t)Bg::Count;
}

Background::~Background()
{
    if (backgrounds) 
        C2D_SpriteSheetFree(backgrounds);
}

void Background::moveRight() 
{
    fx -= fStep;
    mx -= mStep;
    bx -= bStep;
}

/**
 * Perceptually move the character left by moving the background to the right.
 * Moves different layers of background at different speeds to achieve parallax effect.
 * @author P.Duncan
 */
void Background::moveLeft() 
{
    fx += fStep;
    mx += mStep;
    bx += bStep;
}

/**
 * Determine if the right side of all backdrop images are at least one step away from the right side of the screen.
 * @return true iff calling moveRight() would not move any image partially offscreen
 * @author P.Duncan
 */
bool Background::canMoveRight() 
{
    if (fx + bgWidth > TOP_WIDTH + fStep) {
        return true;
    }
    return false;
}

/**
 * Determine if the left side of all backdrop images are at least one step away from the left side of the screen.
 * @return true iff calling moveLeft() would not move any image partially offscreen
 * @author P.Duncan
 */
bool Background::canMoveLeft() 
{
    if (fx + fStep < 0)
        return true;
    return false;
}

/**
 * Draw all four images at their current x-value. All y-values stay the same as initialization (y=0)
 * @author P.Duncan
 */
void Background::Draw() 
{
    C2D_DrawImageAt(C2D_SpriteSheetGetImage(backgrounds, (size_t)Bg::farBackground), fBx, 0, 0.0f);
    C2D_DrawImageAt(C2D_SpriteSheetGetImage(backgrounds, (size_t)Bg::background), bx, 0, 0.0f);
    C2D_DrawImageAt(C2D_SpriteSheetGetImage(backgrounds, (size_t)Bg::midground), mx, 0, 0.0f);
    C2D_DrawImageAt(C2D_SpriteSheetGetImage(backgrounds, (size_t)Bg::foreground), fx, 0, 0.0f);
}