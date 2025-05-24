#ifndef GAME_H
#define GAME_H

#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"

#include "State.h"

class Game{
    private:
        static Game* instance;
        SDL_Window* window;
        SDL_Renderer* renderer;
        State* state;
        
        Game(const char*, int, int); 
        
        int frameStart;
        float dt;
        void CalculateDeltaTime();


    public:
        ~Game();
        static Game& GetInstance();
        State& GetState();
        SDL_Renderer* GetRenderer();
        SDL_Window* GetWindow();

        void Run();

        float GetDeltaTime();
};

#endif