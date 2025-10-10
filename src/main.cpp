#include "Game.h"
#include "StageState.h"
#include "TitleState.h"
#include <iostream>

int main(int argc, char** argv){

    Game& game = Game::GetInstance();
    TitleState* state = new TitleState();
    game.Push(state);
    game.Run();
    game.~Game();
    return 0;
}