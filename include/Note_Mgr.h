#ifndef NOTE_MGR_H
#define NOTE_MGR_H

#include "include/GameEngine/GameEngine.h"

#define MAX_NOTE 256

struct Note_t {
  float x;
  float y;
  int beat;
  int bar;
  double target_time;
};
typedef struct Note_t Note_t;

struct Note_Mgr_t {
  Note_t note_list[MAX_NOTE];
  int w;
  int h;
  int note_speed;
  double current_time;
  int bpm;
  int division;
};
typedef struct Note_Mgr_t Note_Mgr_t;

Note_Mgr_t *NoteMgr_create(void);
void NoteMgr_destory(Note_Mgr_t *mgr);

void NoteMgr_load_note(Note_Mgr_t *mgr);
void NoteMgr_update_note(Note_Mgr_t *mgr);
void NoteMgr_render_note(Note_Mgr_t *mgr, GameEngine *e);

#endif /* NOTE_MGR_H */
