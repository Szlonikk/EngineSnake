#pragma once
#include <SDL2/SDL.h>

class Game {
public:
    Game();
    ~Game();
    static SDL_Renderer* renderer;
    int FPS;
private:
    void Run();
    void Init();
    void ProcessEvents();
    void update();
    void Render();
    void Clean();
    bool IsRunning;
    SDL_Window* Window;
    
};
