#pragma once
#include <citro2d.h>

class Background 
{
    public:
        Background();
        Background(const Background&) = delete;
        Background& operator=(const Background&) = delete;
        ~Background();
        void moveRight();
        void moveLeft();
        bool canMoveRight();
        bool canMoveLeft();
        void Draw();
        bool loaded;
        enum class Bg : size_t { foreground, midground, background, farBackground, Count };
    
    private:
        C2D_SpriteSheet backgrounds = nullptr;

        const int bgWidth = 1024;
        float fx = 0;
        float mx = 0;
        float bx = 0;
        float fBx = 0;
        
        const float fStep = 2, mStep = 1, bStep = .5f;
};