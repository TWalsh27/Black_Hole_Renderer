#pragma once

#include <SDL3/SDL.h>
#include <string>

class Window
{
public:
    Window(std::string  title, int width, int height);
    ~Window();

    bool initialize();

    void clear();
    void present();

    bool processEvents();

    SDL_Renderer* getRenderer();

private:
    std::string title;

    int width;
    int height;

    SDL_Window* window;
    SDL_Renderer* renderer;
};