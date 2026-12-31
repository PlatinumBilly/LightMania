#include "include/GameEngine/GameEngine.h"
#include "SDL3/SDL_render.h"
#include "include/GameLoop.h"
#include "include/base.h"

void ProgrameInit(GameEngine *e) {
  SDL_TRYWithoutReturn(SDL_Init(SDL_INIT_VIDEO));
  SDL_TRY(SDL_CreateWindow("LightMania", 800, 600, 0), e->data.window);
  SDL_TRY(SDL_CreateRenderer(e->data.window, "opengl"), e->data.render);
  SDL_TRYWithoutReturn(TTF_Init());
  e->data.font = TTF_OpenFont("/usr/share/fonts/TTF/JetBrainsMono-Regular.ttf",
                              16); // 该字体仅作为临时测试使用
  SDL_TRYWithoutReturn(e->data.font);
  SDL_StartTextInput(e->data.window);
  return;
cleanup:
  if (e->data.window)
    SDL_DestroyWindow(e->data.window);
  if (e->data.render)
    SDL_DestroyRenderer(e->data.render);
  SDL_Quit();
  free(e);
  e = NULL;
  return;
}

void ProgrameExit(GameEngine *e) {
  SDL_DestroyRenderer(e->data.render);
  SDL_DestroyWindow(e->data.window);
  SDL_Quit();
  TTF_Quit();
}

void DestroyEngine(GameEngine *e) {
  free(e);
  e = NULL;
}

GameEngine *createEngine(void) {
  GameEngine *e = calloc(1, sizeof(GameEngine));
  e->Init = ProgrameInit;
  e->Exit = ProgrameExit;
  e->GameLoop = GameLoop;
  e->DestoryEngine = DestroyEngine;
  return e;
}
