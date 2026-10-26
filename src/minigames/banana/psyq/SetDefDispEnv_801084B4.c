#include "ctx.h"
#include "mini3_libgpu.h"

typedef struct S_801084B4 {
    s16 dispX;                          // DISPENV.disp.x
    s16 dispY;                          // DISPENV.disp.y
    s16 dispW;                          // DISPENV.disp.w
    s16 dispH;                          // DISPENV.disp.h
    s16 screenX;                        // DISPENV.screen.x
    s16 screenY;                        // DISPENV.screen.y
    s16 screenW;                        // DISPENV.screen.w
    s16 screenH;                        // DISPENV.screen.h
    s8 isinter;                         // DISPENV.isinter
    s8 isrgb24;                         // DISPENV.isrgb24
    s8 pad0;                            // DISPENV.pad0
    s8 pad1;                            // DISPENV.pad1
} S_801084B4;

S_801084B4 *SetDefDispEnv_801084B4(S_801084B4 *env, s16 x, s16 y, s16 w, s32 h) {
    env->dispX = x;
    env->dispY = y;
    env->dispW = w;
    env->screenX = 0;
    env->screenY = 0;
    env->screenW = 0;
    env->screenH = 0;
    env->isrgb24 = 0;
    env->isinter = 0;
    env->pad1 = 0;
    env->pad0 = 0;
    env->dispH = h;
    return env;
}
