#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

typedef struct Unk8001F454 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8001F454;

// // Water wobble for Spike's projected verts: entries whose screen y is below waterY (the water surface's screen y) get a frame-based 0..7 triangle-wave offset. Player_Draw calls it when Spike is in a kind-1 (water) area and the camera is not.
void Model_WobbleBelowWater_8001F454(Unk8001F454 *verts, s32 count, s32 waterY) {
    s32 i;
    s32 v;
    s16 t;
    s32 base;

    base = D_800EC410_game.frame;
    for (i = 0; i < count; i++) {
        t = verts[i].unk2;
        if (waterY < t) {
            v = (base + verts[i].unk4 / 64 + t / 4) & 0xF;
            if (v >= 8) {
                v = 0xF - v;
            }
            verts[i].unk0 += v >> 1;
            verts[i].unk2 += v >> 2;
        }
    }
}
