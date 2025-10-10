#include "Game.h"
#include "InputManager.h"
#include "SDL2/SDL_ttf.h"
#include <iostream>

using namespace std;

Game* Game::instance = nullptr;
Game& Game::GetInstance(){
    if(instance == nullptr){
        instance = new Game("Gustavo Santana - 211038235", 1200, 900);
    }
    return *instance;
}

State& Game::GetCurrentState(){
    
    std::unique_ptr<State> top = std::move(stateStack.top());
    state = top.release();
    return *state;
}

State& Game::GetState(){
    return *stateStack.top();
}

Game::Game(const char* title, int width, int height){
    if(instance == nullptr){
        instance = this;
    } else {
        cerr << "Game instance already created!" << endl;
        exit(1);
    }
    int works = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);
    if(works != 0){
        cerr << "SDL_Init Error: " << SDL_GetError() << endl;
        return;
    }

    if(IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF) != (IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF)){
        cerr << "IMG_Init Error: " << IMG_GetError() << endl;
        return;
    }

    if(Mix_Init(MIX_INIT_MP3 | MIX_INIT_OGG) != (MIX_INIT_MP3 | MIX_INIT_OGG)){
        cerr << "Mix_Init Error: " << Mix_GetError() << endl;
        return;
    }
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) != 0) {
        cerr << "Mix_OpenAudio Error: " << Mix_GetError() << endl;
        return;
    }

    Mix_AllocateChannels(32);

    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
    if(window == nullptr){
        cerr << "SDL_CreateWindow Error: " << SDL_GetError() << endl;
        return;
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(renderer == nullptr){
        cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << endl;
        SDL_DestroyWindow(window);
        return;
    }
    TTF_Init();
    if (TTF_Init() == -1) {
        cerr << "TTF_Init Error: " << TTF_GetError() << endl;
        return;
    }
    state = nullptr;
}

SDL_Renderer* Game::GetRenderer(){
    if (renderer == nullptr) {
        std::cerr << "Renderer is not initialized!" << std::endl;
    }
    return renderer;
}

SDL_Window* Game::GetWindow(){
    return window;
}

Game::~Game(){
    TTF_Quit();
    delete state;
    Mix_CloseAudio();
    Mix_Quit();
    IMG_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Game::Run(){ 

    if (stateStack.empty()) {
        if (state)
        {
           stateStack.push(std::unique_ptr<State>(state));
           state=nullptr;
        }
        else{
            std::cerr << "Nenhum estado inicial foi empilhado!" << std::endl;
            return;
        }
    }
    stateStack.top()->Start();
    while(!stateStack.top()->QuitRequested() && !stateStack.empty()){

        CalculateDeltaTime();
        InputManager::GetInstance().Update();

        if (stateStack.top()->PopRequest()) {
            stateStack.pop();
            if (!stateStack.empty()) {
                stateStack.top()->Resume();
            }
        }

        if (state != nullptr) {
            if (!stateStack.empty()) {
                stateStack.top()->Pause();
            }
            stateStack.push(std::unique_ptr<State>(state));
            stateStack.top()->Start();
            state = nullptr;
        }
            

        // 3️⃣ Atualizar e renderizar o estado atual
        if (!stateStack.empty()) {

            stateStack.top()->Update(GetDeltaTime());
            stateStack.top()->Render();
        }


        SDL_RenderPresent(renderer);
        SDL_Delay(33);
    }
}


void Game::CalculateDeltaTime() {
    int currentTicks = SDL_GetTicks();
    dt = (currentTicks - frameStart) / 1000.0f; // em segundos
    frameStart = currentTicks;
}

float Game::GetDeltaTime() {
    return dt;
}

void Game::Push(State* newState){
    if (newState == nullptr) return;
    state = newState;
}