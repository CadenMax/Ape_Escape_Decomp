#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

typedef struct Unk8001F454 {
    s16 sx;                             // projected screen x
    s16 sy;                             // projected screen y
    s16 sz;                             // projected screen z
    s16 unk6;
} Unk8001F454;

// Projected verts whose screen y is greater than waterY get a frame-based 0..7 triangle-wave offset. Only caller Player_Draw passes the player model's verts and the screen y of the player's (posX, waterY, posZ) point, when the player's area kind (area >> 12) is 1 and the camera's is not.
void Model_WobbleBelowWater_8001F454(Unk8001F454 *verts, s32 count, s32 waterY) {
    s32 i;
    s32 v;
    s16 t;
    s32 base;

    base = D_800EC410_game.frame;

    for (i = 0; i < count; i++) {
        t = verts[i].sy;
        if (waterY < t) {
            v = (base + verts[i].sz / 64 + t / 4) & 0xF;
            if (v >= 8) {
                v = 0xF - v;
            }

            verts[i].sx += v >> 1;
            verts[i].sy += v >> 2;
        }
    }
}
