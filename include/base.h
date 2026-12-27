#ifndef BASE_H
#define BASE_H

// SDL基本的头文件
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_log.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

// 标准库文件，或许以后会删掉
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

// 判断是否成功返回
#define SDL_TRYWithoutReturn(expr)                                             \
  do {                                                                         \
    if (!expr) {                                                               \
      SDL_Log("SDL Error:%s", SDL_GetError());                                 \
      goto cleanup;                                                            \
    }                                                                          \
    SDL_Log("%s Init Succeeded ", #expr);                                      \
  } while (0)

#define SDL_TRY(func, res)                                                     \
  do {                                                                         \
    res = func;                                                                \
    if (!res) {                                                                \
      SDL_Log("SDL Error:%s", SDL_GetError());                                 \
      goto cleanup;                                                            \
    }                                                                          \
    SDL_Log("%s init Succeeded", #func);                                       \
  } while (0)

#endif
