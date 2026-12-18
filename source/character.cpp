/**
 * Class to handle the playable character
 * @author P. Duncan
 */

#include "character.h"
#include <citro2d.h>
#include "constants.h"
#include <unistd.h>

/**
 * Constructor Function
 * Initializes the character, loads the images, sets its position to (x, y)
 * @param x
 *      The x-coordinate where the Character is to start
 * @param y
 *      The y-coordinate where the Character is to start
 * @author P.Duncan
 */
Character::Character(int x, int y) {
    // open images
    sprites = C2D_SpriteSheetLoad("romfs:/gfx/sprites.t3x");

    if (!(sprites)) 
        loaded = false; // images did not load properly
    else
        loaded = C2D_SpriteSheetCount(sprites) == (size_t)Img::Count;

    C2D_SpriteFromSheet(&player, sprites, (size_t)imageIndex);
    C2D_SpriteSetCenter(&player, 0.5f, 0.5f); // pivot = center of the image
    C2D_SpriteSetPos(&player, x, y);

    imageIndex = 0;
    xPosition = x;
    yPosition = y;
    width = 48;
    height = 48;
}

// destructor; unload the sprite sheet
Character::~Character(void)
{
    if (sprites) 
        C2D_SpriteSheetFree(sprites);
}

/**
 * Draws the character at its current frame and position
 * @author P.Duncan
 */
void Character::Draw() 
{
    C2D_SpriteFromSheet(&player, sprites, (size_t)imageIndex);
    C2D_SpriteSetCenter(&player, 0.5f, 0.5f); // pivot = center of the image
    C2D_SpriteSetPos(&player, xPosition, yPosition);
    C2D_DrawSprite(&player);
}

/**
 * Move the character right by its predefined step size
 * @author P.Duncan
 */
void Character::moveRight() {
    xPosition += stepSize;
}

/**
 * Move the character left by its predefined step size
 * @author P.Duncan
 */
void Character::moveLeft() {
    xPosition -= stepSize;
}

/**
 * Determine if the character can move right without passing the edge of the screen
 * @return true iff the right edge of the character is at least one step away from the screen edge
 * @author P.Duncan
 */
bool Character::canMoveRight() {
    return xPosition + width/2 + stepSize <= TOP_WIDTH;
}

/**
 * Determine if the character is at the center of the screen. Character never moves in y-axis, so y = yCenter is always true
 * @return true iff the character is at (xCenter, yCenter)
 * @author P.Duncan
 */
bool Character::canMoveLeft() {
    return xPosition - stepSize - width/2 >= 0;
}

/**
 * Determine if the character is at the center of the screen. Character never moves in y-axis, so y = yCenter is always true
 * @return true iff the character is at (xCenter, yCenter)
 * @author P.Duncan
 */
bool Character::isCentered() {
    return xPosition == TOP_WIDTH/2;
}

/**
 * Moves the character to the next frame in its forward row sequence, or starts the forward row sequence if not already in it
 * @author P.Duncan
 */
void Character::nextImageRight() {
    if (imageIndex <= 2) {
       imageIndex += 0.125f;
    } else {
        imageIndex = 0;
    }
}

/**
 * Moves the character to the next frame in its reverse row sequence, or starts the reverse row sequence if not already in it
 * @author P.Duncan
 */
void Character::nextImageLeft() {
    if (4 <= imageIndex && imageIndex <= 6) {
       imageIndex += 0.125f;
    } else {
        imageIndex = 4;
    }
}

/**
 * Moves the character to the next from in its hook sequence, choosing forward hook or reverse hook
 * depending on if the character was immediately previously in its forward or reverse sequence
 */
void Character::nextImageFish() {
    // If the character was in right position or at the end of right fishing cycle
    if (imageIndex <= 3) {
        imageIndex = 8;
    // If the character was in left position or at the end of left fishing cycle
    } else if ((4 <= imageIndex && imageIndex <= 7)) {
        imageIndex = 14;
    // If character is already in fishing cycle, keep going through cycle
    } else if (imageIndex != 13 && imageIndex != 19) {
        imageIndex++;
    // If character is at end of either fishing cycle, return them to rowing in that direction
    } else if (imageIndex == 13) {
        imageIndex = 0;
    } else if (imageIndex == 19) {
        imageIndex = 4;
    }
}