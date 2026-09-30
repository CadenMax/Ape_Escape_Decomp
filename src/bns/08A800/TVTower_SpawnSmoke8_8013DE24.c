#include "ctx.h"

typedef struct Actor {
    char pad[0x74];
    s32 unk74;
} Actor;

typedef struct Rect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern Rect D_80143718_fxScripts;
extern void Effect_SpawnFrom_8006974C(s32, Actor *, Rect *, s32);

void TVTower_SpawnSmoke8_8013DE24(Actor *arg0, s32 arg1, s32 arg2) {
    s32 i;

    i = 8;
    do {
        Effect_SpawnFrom_8006974C(0xCE, arg0, &D_80143718_fxScripts, 0);
        i -= 1;
    } while (i > 0);
}
