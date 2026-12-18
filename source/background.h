#pragma once

namespace Background 
{
    void moveRight();
    void moveLeft();
    bool canMoveRight();
    bool canMoveLeft();
    void Draw();

    const int width = 1024;
    extern float fx, mx, bx, fBx;
    
    const float fStep = 2, mStep = 1, bStep = .5f;
};