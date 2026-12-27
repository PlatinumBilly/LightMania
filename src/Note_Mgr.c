#include "include/Note_Mgr.h"
#include <stdlib.h>

#define JUDGE_LINE_Y 590

void NoteMgr_destory(Note_Mgr_t *mgr) {
  free(mgr);
  return;
}

Note_Mgr_t *NoteMgr_create(void) {
  Note_Mgr_t *mgr = (Note_Mgr_t *)malloc(sizeof(Note_Mgr_t));
  *mgr = (Note_Mgr_t){
      .bpm = 120,
      .w = 10,
      .h = 20,
      .note_speed = 10,
      .division = 4,
  };
  return mgr;
}

void NoteMgr_render_note(Note_Mgr_t *mgr, GameEngine *e) {
  for (int i = 0; i < 3; i++) {
    SDL_FRect dst = {
        .x = mgr->note_list[i].x,
        .y = mgr->note_list[i].y,
        .w = mgr->w,
        .h = mgr->h,
    };
    SDL_Log("nodelist[%d].y = %f", i, mgr->note_list[i].y);
    SDL_RenderRect(e->data.render, &dst);
  }
}

void NoteMgr_update_note(Note_Mgr_t *mgr) {
  for (int i = 0; i < 3; i++) {
    mgr->note_list[i].y =
        JUDGE_LINE_Y -
        (mgr->note_list[i].target_time - mgr->current_time) * mgr->note_speed;
  }
  return;
}

void NoteMgr_load_note(Note_Mgr_t *mgr) {
  double ms_per_beat = 60000.0 / mgr->bpm;
  for (int i = 0; i < 3; i++) {
    mgr->note_list[i].target_time =
        ((mgr->note_list[i].bar * mgr->division) + mgr->note_list[i].beat) *
        ms_per_beat;
  }
  return;
}
