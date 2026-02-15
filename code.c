#define SDL_MAIN_HANDLED

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <SDL.h>

#ifdef __TINYC__
#undef main
#endif

#define WINDOW_TITLE      "test program with SDL2"
#define WINDOW_WIDTH                         1920
#define WINDOW_HEIGHT                        1080
#define SCREEN_WIDTH                         1920
#define SCREEN_HEIGHT                        1080
#define WINDOW_FULLSCREEN                       0

int32_t main(int32_t argc, char **argv) {
  if(SDL_Init(SDL_INIT_EVERYTHING) != 0) {
    printf("SDL_Init Error: %s\n", SDL_GetError());
    return 1;
  }

  SDL_SetHint(SDL_HINT_RENDER_DRIVER, "direct3d");
  
  SDL_Window* window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, 
    SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 
    WINDOW_FULLSCREEN ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);

  if(!window) {
    printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 
    SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED | 
    SDL_RENDERER_TARGETTEXTURE);

  if(!renderer) {
    printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
  
  SDL_Texture* screen = SDL_CreateTexture(renderer,
    SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 
    SCREEN_WIDTH, SCREEN_HEIGHT);

  if(!screen) {
    printf("SDL_CreateTexture Error: %s\n", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
  SDL_RaiseWindow(window);

  int32_t running = 1;
  SDL_Event event;

  while(running) {
    while(SDL_PollEvent(&event)) {
      switch(event.type) {
      case SDL_QUIT:
        running = 0;
        break; 
      case SDL_KEYDOWN:
        switch(event.key.keysym.sym) {
        case SDLK_ESCAPE:
          running = 0;
          break;
        case SDLK_SPACE:
          printf("Spacebar pressed!\n");
          break;
        }
        break;
        
      case SDL_MOUSEBUTTONDOWN:
        printf("Mouse button pressed at (%d, %d)\n",
                event.button.x, event.button.y);
        break;
      }
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rect = {100, 100, 200, 150};
    SDL_RenderFillRect(renderer, &rect);

    SDL_RenderPresent(renderer);
  }
  
  SDL_DestroyTexture(screen);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
