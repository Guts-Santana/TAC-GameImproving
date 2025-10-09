#ifndef GAME_H
#define GAME_H

#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"

#include "State.h"
#include "stack"
#include "iostream"

class Game{
    private:
        static Game* instance;
        SDL_Window* window;
        SDL_Renderer* renderer;
        State* state;
        
        std::stack<std::unique_ptr<State>> stateStack;

        Game(const char*, int, int); 
        
        int frameStart;
        float dt;
        void CalculateDeltaTime();


    public:
        ~Game();
        static Game& GetInstance();
        State& GetState();
        State& GetCurrentState();
        SDL_Renderer* GetRenderer();
        SDL_Window* GetWindow();

        void Run();

        float GetDeltaTime();
        void Push(State* state);
};

#endif