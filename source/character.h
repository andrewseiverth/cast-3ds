/**
 * @class Character
 * @brief Represents the playable character for the game
 * @author P. Duncan
 * 
 * Attributes:
 * - imageIndex (float): The current index of {@code sprite} at which the character is drawn
 * - width (int): The pixel width of all images used
 * - height (int): The pixel height of all images used
 * - xPosition (int): The x-coordinate at which the character was last drawn
 * - yPosition (int): The y-coordinate at which the character was last drawn
 * - stepSize (const int): The number of steps the character should move when moveRight() or moveLeft() are called
 * 
 * Objects:
 * sprite (FEHImage[]): Array of images containing four rowing frames and six hooking frames for both forward and reverse motion    
 * 
 * Methods:
 * - Character: Initializes the character, loads the images, sets its position to the passed values
 * - moveRight: Moves {@code stepSize} pixels to the right
 * - moveLeft: Moves {@code stepSize} pixels to the left
 * - nextImageRight: Moves the character to the next frame in its forward row sequence, or starts the forward row sequence if not already in it
 * - nextImageLeft: Moves the character to the next frame in its reverse row sequence, or starts the reverse row sequence if not already in it
 * - nextImageFish: Moves the character to the next from in its hook sequence, choosing forward hook or reverse hook
 *                  depending on if the character was immediately previously in its forward or reverse sequence
 * - canMoveRight: Determine if the character can move right without going off the screen
 * - canMoveLeft: Determine if the character can move left without going off the screen
 * - isCentered: Determine if the character is at the center of the screen
 * - Draw: Draws the character at its current frame and position
 * - closeSprite: Closes all opened images

 */

#pragma once
#include <citro2d.h>

class Character {
    public:
        Character(int x, int y);
        Character(const Character&) = delete;
        Character& operator=(const Character&) = delete;
        ~Character(); // destructor
        void free(void);
        void moveRight();
        void moveLeft();
        void nextImageRight();
        void nextImageLeft();
        void nextImageFish();
        bool canMoveRight();
        bool canMoveLeft();
        bool isCentered();
        void Draw();
        void closeSprite();
        bool loaded;
        enum class Img : size_t { forwardRow1, forwardRow2, forwardRow3, forwardRow4, reverseRow1, reverseRow2, reverseRow3, reverseRow4, forwardHook1, forwardHook2, forwardHook3, forwardHook4, forwardHook5, forwardHook6, reverseHook1, reverseHook2, reverseHook3, reverseHook4, reverseHook5, reverseHook6, Count};

    private:    
        C2D_Sprite player;
        C2D_SpriteSheet sprites = nullptr;
        float imageIndex;
        int width, height;
        float xPosition, yPosition;
        const int stepSize = 2;
};