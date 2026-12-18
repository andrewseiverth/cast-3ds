#pragma once
#include <citro2d.h>

class MenuButton
{
public:
    MenuButton() = default;                       // new
    MenuButton(C2D_Image image, int x, int y);
    void draw();
    bool clicked();
private:
    C2D_Image button{};                           // {} zero-initializes it
    int xPosition = 0, yPosition = 0;
};