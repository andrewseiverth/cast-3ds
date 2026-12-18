#pragma once

namespace Background 
{
    void moveRight();
    void moveLeft();
    bool canMoveRight();
    bool canMoveLeft();
    void Draw();

    const int width = 1024;
    extern int fx, mx, bx, fBx;
    
    const int fStep = 4, mStep = 2, bStep = 1;
};