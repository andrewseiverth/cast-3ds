#include "assets.h"
#include "constants.h"
#include "background.h"

/**
 * Perceptually move the character right by moving the background to the left.
 * Moves different layers of background at different speeds to achieve parallax effect.
 * @author P.Duncan
 */

using namespace Background;

float Background::fx  = 0;
float Background::mx  = 0;
float Background::bx  = 0;
float Background::fBx = 0;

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
void Background::moveLeft() {
    fx += fStep;
    mx += mStep;
    bx += bStep;
}

/**
 * Determine if the right side of all backdrop images are at least one step away from the right side of the screen.
 * @return true iff calling moveRight() would not move any image partially offscreen
 * @author P.Duncan
 */
bool Background::canMoveRight() {
    if (fx + width > TOP_WIDTH + fStep) {
        return true;
    }
    return false;
}

/**
 * Determine if the left side of all backdrop images are at least one step away from the left side of the screen.
 * @return true iff calling moveLeft() would not move any image partially offscreen
 * @author P.Duncan
 */
bool Background::canMoveLeft() {
    if (fx + fStep < 0)
        return true;
    return false;
}

/**
 * Draw all four images at their current x-value. All y-values stay the same as initialization (y=0)
 * @author P.Duncan
 */
void Background::Draw() {
    C2D_DrawImageAt(Assets::background(Bg::farBackground), fBx, 0, 0.0f);
    C2D_DrawImageAt(Assets::background(Bg::background), bx, 0, 0.0f);
    C2D_DrawImageAt(Assets::background(Bg::midground), mx, 0, 0.0f);
    C2D_DrawImageAt(Assets::background(Bg::foreground), fx, 0, 0.0f);
}