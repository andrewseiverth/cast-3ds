#include "audio.h"
#include "background.h"
#include "constants.h"
#include <3ds.h>
#include <citro2d.h>
#include <cstdlib>
#include "character.h"
#include "menu.h"
#include <string>
#include "FEHRandom.h"
#include <iostream>
#include "assets.h"

using namespace std;

// prototypes
int runGame(C3D_RenderTarget *top, C3D_RenderTarget *bottom);
void handleMovement(u32 kHeld, Character *player, Background *landscape);
int fish (int bait_level, int *rarityIndex);
void dispFish(int fishNum, int *rarityIndex, C3D_RenderTarget *top, C3D_RenderTarget *bottom);
bool fishReel(int *rarityIndex);

// helper functions
void waitBack(C3D_RenderTarget *bottom);
void darkenScreen(C3D_RenderTarget *top);
void wait(float seconds);
void refresh(Character& player, Background& landscape, C3D_RenderTarget *top, C3D_RenderTarget *bottom);

int main() {
    // Init services
    romfsInit();
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();
    
    // load audio
    Audio::init();
    Audio::load(Audio::Track::ButtonClick);
    Audio::load(Audio::Track::Row);
    Audio::load(Audio::Track::Cast);
    Audio::load(Audio::Track::Reel);
    Audio::load(Audio::Track::LoseFish);
    Audio::load(Audio::Track::MenuMusic);
    Audio::load(Audio::Track::MainMusic);

    // create screen render targets
    C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    C3D_RenderTarget* bottom = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

    while (aptMainLoop())
    {
        bool startGame = false;
        {
            Menu mainMenu(top, bottom);                                   // loads the menu sheet
            if (mainMenu.loaded)
                startGame = mainMenu.run();       // true = Play, false = Quit
        }   // mainMenu destroyed here: menu sheet freed while graphics still run

        if (!startGame)
            break;

        // else, run the game
        runGame(top, bottom);
        Assets::unload();
        Assets::unloadFish();
    }

    // Close stuff out before the game closes
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    Audio::shutdown();
    romfsExit();
    return 0;
}

int runGame(C3D_RenderTarget *top, C3D_RenderTarget *bottom)
{
    // Force a fresh texture binding if a sheet address was reused.
    C2D_Prepare();

    // Create the player sprite
    Character player(TOP_WIDTH/2, 160); // create character and put it mid-screen
    Background landscape;
    if (!landscape.loaded || !player.loaded || !Assets::load() || !Assets::loadFish())
    {
        consoleInit(GFX_BOTTOM, NULL);
        printf("Sheet load FAILED\n");
        printf("Press START to exit\n");
        while (aptMainLoop()) 
        {
            hidScanInput();
            if (hidKeysDown() & KEY_START) return 0;
            gfxFlushBuffers();
            gfxSwapBuffers();
            gspWaitForVBlank();
        }
        return 1;
    }

    int fishNum;
    int bait_value = 1;
    int fish_caught[numFish] = {};
    int currentStats[5] = {0};

    // TODO: check for save file. if exists, ask user if they want to play from it

    Audio::play(Audio::Track::MainMusic);

    while (aptMainLoop()) 
    {
        Audio::update();
        hidScanInput();
        u32 kDown = hidKeysDown();
        u32 kHeld = hidKeysHeld();

        if (kDown & KEY_START)
            return 0;   // return to menu
        if (kDown & KEY_A)
        {
            // fish
            Audio::play(Audio::Track::Cast);
            //Set the sprite to the first fishing image in the correct direction
            player.nextImageFish(); 
            refresh(player, landscape, top, bottom);
            fishNum = -1; // why?
            int rarityIndex = 0;

            fishNum = fish(bait_value, &rarityIndex); // fish first
            if(fishReel(&rarityIndex)) // play game to cast in
            {
                // fish was caught!
                Audio::play(Audio::Track::Reel);

                // animations
                wait(0.1);
                // Run this six times to go through all 6 images of the hook animation (first is already drawn)
                for (int i = 2; i <= 6; i++) 
                {
                    player.nextImageFish();
                    refresh(player, landscape, top, bottom);
                    wait(0.075);
                }
                if (fishNum > 0) 
                {
                    fish_caught[fishNum - 1]++;
                    currentStats[0]++;
                }
                
                // display fish caught
                darkenScreen(top);
                dispFish(fishNum, &rarityIndex, top, bottom);

                // add coins from fish
                int coins;
                if (rarityIndex >= 0) 
                {
                    // Fish is worth 5*2^r coins where r is rarity index
                    coins = 5*pow(2, rarityIndex); // coin price increases exponentially with tier
                    currentStats[1] += coins;
                }
                player.nextImageFish();
            }
            else
            {
                // didn't catch fish
                Audio::play(Audio::Track::LoseFish);
                player.nextImageRight();
                wait(.2); // debounce
            }
            
            //Once user clicks out of fish display, return the image to rowing
            refresh(player, landscape, top, bottom);
        }

        handleMovement(kHeld, &player, &landscape);

        refresh(player, landscape, top, bottom);
    }

    // default to supress warning (this shouldn't happen)
    return 99;
}

void refresh(Character& player, Background& landscape, C3D_RenderTarget *top, C3D_RenderTarget *bottom)
{
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(top, C2D_Color32(20, 20, 40, 255));
    C2D_SceneBegin(top);
    landscape.Draw();
    player.Draw();
    C2D_TargetClear(bottom, C2D_Color32(0, 0, 0, 255));
    C2D_SceneBegin(bottom);

    C3D_FrameEnd(0);
}

void handleMovement(u32 kHeld, Character *player, Background *landscape) 
{
    if (kHeld & KEY_RIGHT) 
    {
        if (player->isCentered() && landscape->canMoveRight()) {
            landscape->moveRight();
            player->nextImageRight();
        } 
        else if (player->canMoveRight()) 
        {
            player->moveRight();
            player->nextImageRight();
        }
    } 
    else if (kHeld & KEY_LEFT) 
    {
        if (player->isCentered() && landscape->canMoveLeft()) {
            landscape->moveLeft();
            player->nextImageLeft();
        } 
        else if (player->canMoveLeft()) 
        {
            player->moveLeft();
            player->nextImageLeft();
        }
    }
}

/**
 * Go fishing and wait until a fish is caught.
 * @author P. Duncan
 * @author A. Seiverth
 * @param int
 *      An int that contains the current bait level
 * @param int*
 *      An pointer to an int representing the rarityIndex of the fish attempting to be caught. Will calculated set in function
 */
int fish (int bait_level, int *rarityIndex) 
{
    const float maxNum = 32767; // max number that random function generates
    int fishNum = -1; // default is no fish caught
    int randNum = Random.RandInt(); // Random int [0, 32767]

    wait(randNum/maxNum*10); // you gotta fish for a little bit before you can catch smth (max 10 secs)

    if (randNum <= .95*(float)maxNum)
    {
        // smth was caught, let's fish
        fishNum = 16 * bait_level * (randNum / 32768.0) + 1; // function to return random number of fish
        cout << fishNum << endl;
    }

    // Find rarity index of fish caught
    // Increment rarityIndex until it is the index for the rarest category the fish number satisfies
    while (*rarityIndex < numTiers && fishNum > fishAtTier[*rarityIndex]) 
    {
        (*rarityIndex)++;
    }

    return fishNum;
}

/**
 * Display the "You caught a fish message"
 * @author P. Duncan
 * @author A. Seiverth
 * @param int
 *      An int representing the fish number that can potentially be caught
 * @param FEHImage*
 *      A pointer to array of FEHImage objects that hold the pictures of fish
 * @param int*
 *      An pointer to an int representing the rarityIndex of the fish attempting to be caught
 */
void dispFish(int fishNum, int *rarityIndex, C3D_RenderTarget *top, C3D_RenderTarget *bottom) 
{   
    C2D_TextBuf buffer = C2D_TextBufNew(128);
    if (!buffer) return;
    C2D_Text fishName, length_, weight_, fishRarity_;

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_SceneBegin(top);
    Assets::drawImage(Img::DisplayMessage, 96, 40);
    
    if (fishNum > 0) 
    {   
        //Convert floats of length and weight to only have 3 digits and a decimal point
        //Length: [10, 45]      Weight: [1.5, 15]
        string length = to_string(Random.RandInt()/(Random.maxNum/35.0) + 10), weight = to_string(Random.RandInt()/(Random.maxNum/13.5) + 1.5);
        length = length.substr(0, 4);
        weight = weight.substr(0, 4);

        Assets::drawFish(fishNum - 1, 129, 88);
        C2D_TextParse(&fishName, buffer, fishNames[fishNum-1].c_str());
        C2D_TextParse(&length_, buffer, length.c_str());
        C2D_TextParse(&weight_, buffer, weight.c_str());
        C2D_TextParse(&fishRarity_, buffer, fishRarity[*rarityIndex].c_str());
    } 
    else 
    {
        C2D_TextParse(&fishName, buffer, "Nothing");
        C2D_TextParse(&length_, buffer, "0.00");
        C2D_TextParse(&weight_, buffer, "0.00");
        C2D_TextParse(&fishRarity_, buffer, "Chud");
    }

    C2D_DrawText(&fishName, C2D_WithColor, 215, 83, 0, .5f, .5f, HEX_TO_C2D(WHITE));
    C2D_DrawText(&length_, C2D_WithColor, 245, 108, 0, .35f, .35f, HEX_TO_C2D(WHITE));
    C2D_DrawText(&weight_, C2D_WithColor, 245, 124, 0, .35f, .35f, HEX_TO_C2D(WHITE));
    C2D_DrawText(&fishRarity_, C2D_WithColor, 245, 139, 0, .35f, .35f, HEX_TO_C2D(fishRarityColors[*rarityIndex]));

    C3D_FrameEnd(0);

    waitBack(bottom);
}

// TODO: implement fishing mini-games
// returns true if fish caught
bool fishReel(int *rarityIndex)
{
    return true;
}

// displays little back button on the bottom screen
void waitBack(C3D_RenderTarget *bottom)
{
    C2D_TextBuf buffer = C2D_TextBufNew(32);
    if (buffer)
    {
        C2D_Text prompt;
        C2D_TextParse(&prompt, buffer, "Tap or Press B to exit.");

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TargetClear(bottom, C2D_Color32(0, 0, 0, 255));
        C2D_SceneBegin(bottom);
        C2D_DrawText(&prompt, C2D_AlignCenter | C2D_WithColor, BOTTOM_WIDTH / 2, 200, 0, 0.65f, 0.65f, C2D_Color32(255, 255, 255, 255));
        C3D_FrameEnd(0);
        C2D_TextBufDelete(buffer);
    }

    while (aptMainLoop())
    {
        Audio::update();
        gspWaitForVBlank();
        hidScanInput();
        if (hidKeysDown() & (KEY_TOUCH | KEY_B))
        {
            Audio::play(Audio::Track::ButtonClick);
            return;
        }
    }
}

// Darkens the top screen
void darkenScreen(C3D_RenderTarget *top)
{
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_SceneBegin(top);

    C2D_DrawRectSolid(0, 0, 0, TOP_WIDTH, TOP_HEIGHT, C2D_Color32(0, 0, 0, 127));

    C3D_FrameEnd(0);

    return;
}

// Round to the nearest frame at 60 Hz, with at least one frame for positive delays.
void wait(float seconds)
{
    if (seconds <= 0.0f) return;

    int frames = seconds * 60.0f + 0.5f;
    if (frames == 0) frames = 1;

    while (frames > 0 && aptMainLoop())
    {
        Audio::update();
        gspWaitForVBlank();
        --frames;
    }
}
