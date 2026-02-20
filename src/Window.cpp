#include "Window.hpp"


Window::Window(int w, int h) : width(w), height(h){

	// See last example for comments
	if ( SDL_Init( SDL_INIT_VIDEO ) < 0 ) {
        throw std::runtime_error(std::string("SDL_Init: ") + SDL_GetError());
    } 

    window = SDL_CreateWindow("Raytracer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
	if ( !window ) {
        throw std::runtime_error(std::string("SDL_CreateWindow: ") + SDL_GetError());
	}

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if ( !renderer ) {
        throw std::runtime_error(std::string("SDL_CreateRenderer: ") + SDL_GetError());
	}

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, width, height);
	if ( !texture ) {
        throw std::runtime_error(std::string("SDL_CreateTexture: ") + SDL_GetError());
	}
}


void Window::update(const std::vector<Color>& render){

    std::vector<uint8_t> buffer(width * height * 3);


    for (int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            int idx = (y * width + x) * 3;

            buffer[idx + 0] = uint8_t(render[int(idx/3)].r());
            buffer[idx + 1] = uint8_t(render[int(idx/3)].g());
            buffer[idx + 2] = uint8_t(render[int(idx/3)].b());
        }
    }

    SDL_UpdateTexture(texture, nullptr, buffer.data(), this->width * 3);
    
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);

    SDL_RenderPresent(renderer);
}


bool Window::poll(){
    SDL_Event e;

    while (SDL_PollEvent(&e)){
        if (e.type == SDL_QUIT){
            return false;
        }
    }
    return true;
}


void Window::kill(){
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}