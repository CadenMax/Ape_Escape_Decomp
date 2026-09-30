#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Box;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos;

extern Game D_800EC410_game;

// // D_800AF260_groundShapes shapes 3-6, 0x2A-0x2D (0x4A-0x4D fall through): 0x80-wide strips along x or z (or both near the centre) at height size[1]; solid only while Game.queryMode == 1 (probe)
s32 Ground_ShapeProbeStrip_8004E464(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {
    s16 dir;
    s32 x;
    s32 z;

    *arg3 = 0;
    if (D_800EC410_game.queryMode != 1) {
    fail:
        return 0;
    }
    if (arg0 == 3 || arg0 == 5) {
        dir = 2;
    } else if (arg0 == 6 || arg0 == 4) {
        dir = 1;
    } else {
        x = arg2->x;
        if (x < 0) {
            x = -x;
        }
        if (x < 0x41) {
            z = arg2->z;
            if (z < 0) {
                z = -z;
            }
            if (z < 0x41) {
                dir = 3;
                goto check;
            }
        }
        switch (arg0) {
        case 0x2A:
            dir = (arg2->z > arg2->x) ? 1 : 2;
            break;
        case 0x2B:
            dir = (-arg2->x < arg2->z) ? 2 : 1;
            break;
        case 0x2C:
            dir = (arg2->z > arg2->x) ? 2 : 1;
            break;
        case 0x2D:
            dir = (-arg2->x < arg2->z) ? 1 : 2;
            break;
        }
    }
check:
    if (dir == 1) {
        if ((u32)(arg2->x + 0x40) >= 0x81U) {
            goto fail;
        }
        if (arg1->unk4 < arg2->z) {
            goto fail;
        }
        if (arg2->z >= -arg1->unk4) {
            goto ok;
        }
        goto fail;
    } else if (dir == 2) {
        if ((u32)(arg2->z + 0x40) >= 0x81U) {
            goto fail;
        }
        if (arg1->unk0 < arg2->x) {
            goto fail;
        }
        if (arg2->x < -arg1->unk0) {
            goto fail;
        }
    }
ok:
    *arg3 = arg1->unk2;
    return 1;
}
