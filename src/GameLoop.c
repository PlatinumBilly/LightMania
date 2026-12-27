#include "GameLoop.h"
#include "GameEngine/GameEngine.h"
#include "include/Note_Mgr.h"
#include "include/RenderText/RenderText.h"

#define JUDGE_LINE_Y 590

static bool ProgrameRunning = true;

void GameLoop(GameEngine *e) {
  Note_Mgr_t *mgr = NoteMgr_create();
  mgr->note_list[0] = (Note_t){.x = 200, .beat = 1, .bar = 2};
  mgr->note_list[1] = (Note_t){.x = 200, .beat = 2, .bar = 2};
  mgr->note_list[2] = (Note_t){.x = 200, .beat = 3, .bar = 3};
  NoteMgr_load_note(mgr);
  while (ProgrameRunning) {
    SDL_SetRenderDrawColor(e->data.render, 255, 255, 255, 255);
    SDL_RenderClear(e->data.render);
    while (SDL_PollEvent(&e->data.event)) {
      if (e->data.event.type == SDL_EVENT_QUIT) {
        SDL_Log("Programe Quit\n");
        ProgrameRunning = false;
      }
    }
    SDL_Delay(1);
    mgr->current_time += 1;
    SDL_SetRenderDrawColor(e->data.render, 0, 0, 0, 255);
    // update every note
    NoteMgr_update_note(mgr);
    // Render judge line
    SDL_SetRenderDrawColor(e->data.render, 0, 0, 0, 255);
    SDL_RenderLine(e->data.render, 800, JUDGE_LINE_Y, 0, JUDGE_LINE_Y);
    // Render notes
    RenderText(e, 300, 100, "current_time:%.2f", mgr->current_time);
    NoteMgr_render_note(mgr, e);
    SDL_RenderPresent(e->data.render);
    SDL_Delay(20);
  }
  NoteMgr_destory(mgr);
  return;
}
