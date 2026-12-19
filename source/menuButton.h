#pragma once
#include <citro2d.h>

class MenuButton
{
public:
    MenuButton() = default;
    MenuButton(C2D_Image image, int x, int y);
    void draw();
    bool clicked();
private:
    C2D_Image button{};     
    int heights[5] = {44, 37, 50, 43, 44};
    int width = 188;
    int xPosition = 0, yPosition = 0;
};