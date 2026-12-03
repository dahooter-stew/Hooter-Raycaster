#include "Game/Game.h"

int main(int argc, char* argv[]) 
{
    // #ifdef _WIN32
    // AttachConsoleWindow();
    // #endif

    Game Hooter("Hooter", 320, 200, 3);
    Hooter.StartAndRun();

    return 0;
}
