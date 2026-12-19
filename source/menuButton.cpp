#include <citro2d.h>
#include "menuButton.h"

MenuButton::MenuButton(C2D_Image image, int x, int y)
{
    button = image;
    xPosition = x;
    yPosition = y;
}

void MenuButton::draw(void)
{
    C2D_DrawImageAt(button, xPosition, yPosition, 0);
}

bool MenuButton::clicked(void)
{
    // check if the button is clicked
    if (!(hidKeysDown() & KEY_TOUCH)) return false;   // only when a touch starts

    touchPosition touch;
    hidTouchRead(&touch);
    
    if (touch.px >= xPosition && touch.px <= xPosition + width)
    {
        if (touch.py >= yPosition && touch.py <= yPosition + 44)
        {
            return true;
        }
    }
    return false;
}