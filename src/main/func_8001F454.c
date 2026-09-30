#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

typedef struct Unk8001F454 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8001F454;

// // For each 8-byte entry with +2 > arg2, adds a frame-based wobble (0..7 triangle wave) to +0 and +2. Only caller Player_Draw.
void func_8001F454(Unk8001F454 *arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 v;
    s16 t;
    s32 base;

    base = D_800EC410.frame;
    for (i = 0; i < arg1; i++) {
        t = arg0[i].unk2;
        if (arg2 < t) {
            v = (base + arg0[i].unk4 / 64 + t / 4) & 0xF;
            if (v >= 8) {
                v = 0xF - v;
            }
            arg0[i].unk0 += v >> 1;
            arg0[i].unk2 += v >> 2;
        }
    }
}
