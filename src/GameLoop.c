#include "GameLoop.h"
#include "GameEngine//GameEngine.h"
#include "include/RenderText/RenderText.h"

static bool ProgrameRunning = true;
static char inputBuffer[32] = {0};
static int inputLen = 0;
static double current_time = 0.00; // Unit: ms
static int note_speed = 5;

struct Node_t {
  int x;
  double y;
  double target_time;
};
typedef struct Node_t Node_t;

Node_t note_list[3] = {
    {.x = 20, .target_time = 30.0},
    {.x = 20, .target_time = 40.0},
    {.x = 20, .target_time = 50.0},
};

void GameLoop(GameEngine *e) {
  while (ProgrameRunning) {
    SDL_RenderClear(e->data.render);
    while (SDL_PollEvent(&e->data.event)) {
      if (e->data.event.type == SDL_EVENT_QUIT) {
        SDL_Log("Programe Quit\n");
        ProgrameRunning = false;
      }
    }
    SDL_Delay(1);
    current_time += 1;
    SDL_SetRenderDrawColor(e->data.render, 0, 0, 0, 255);
    SDL_FRect dst = {
        .x = note_list[0].x,
        .y = 10 - (note_list[1].target_time - current_time) * note_speed,
        .w = 100,
        .h = 200,
    };
    RenderText(e, 300, 100, "%.2f", current_time);
    SDL_RenderRect(e->data.render, &dst);

    SDL_SetRenderDrawColor(e->data.render, 255, 255, 255, 255);
    // SDL_RenderClear(e->data.render);

    SDL_RenderPresent(e->data.render);
    SDL_Delay(20);
  }
  return;
}

void CatchEvent(GameEngine *e) {
  while (SDL_PollEvent(&e->data.event)) {
    switch (e->data.event.type) {
    case SDL_EVENT_QUIT:
      SDL_Log("\n Quit event recevie.");
      ProgrameRunning = false;
      break;
    case SDL_EVENT_TEXT_INPUT:
      for (int i = 0; e->data.event.text.text[i] && inputLen < 31; i++) {
        inputBuffer[inputLen++] = e->data.event.text.text[i];
        inputBuffer[inputLen] = '\0';
      }
      break;
    case SDL_EVENT_KEY_DOWN:
      if (e->data.event.key.key == SDLK_RETURN) {
        inputBuffer[0] = '\0';
        inputLen = 0;
      }
      break;
    default:
      break;
    }
  }
}
