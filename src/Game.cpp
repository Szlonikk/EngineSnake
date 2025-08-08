#include "Game.hpp"
#include <SDL2/SDL.h>
#include <iostream>
#include "WindowSettings.hpp"
Game::Game() : isRunning(true), window(nullptr), renderer(nullptr), FPS(60) {   
}

Game::~Game() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

Game::Init(){
    int flags=0;
    if(WindowSettings::FullScreen==true){
        flags=SDL_WINDOW_FULLSCREEN;
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        isRunning = false;
        return;
    }

    window = SDL_CreateWindow(WindowSettings::Title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              WindowSettings::Width, WindowSettings::Height, flags);
    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        isRunning = false;
        return;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        isRunning = false;
        return;
    }
}

void Game::run() {
    
    while (isRunning) {
        processEvents();
        update();
        render();
        
    }
}

void Game::processEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            isRunning = false;
        }
    }
}

void Game::update() {
    // aktualizacja gry (na razie pusta)
}

void Game::render() {
    // ustaw kolor tła: niebieski (R, G, B, A)
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}
