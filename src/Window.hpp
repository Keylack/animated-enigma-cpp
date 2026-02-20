#ifndef WINDOW_HPP
#define WINDOW_HPP


#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <vector>
#include "Color.hpp"
#include <stdexcept>
#include <string>

struct Window{

    int width, height;
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

    Window(int w, int h);

    void update(const std::vector<Color>& render);


    bool poll();

    void kill();
};



#endif 