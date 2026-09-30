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

// // D_800AF260_groundShapes shapes 0x2E-0x35: like func_8004E464 but the strip or corner is offset 0x100 from the centre; solid only while Game.queryMode == 1 (probe)
s32 Ground_ShapeProbeStripOffset_8004E65C(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {
    s16 dir;
    s16 offx;
    s16 offz;

    *arg3 = 0;
    if (D_800EC410_game.queryMode != 1) {
    fail:
        return 0;
    }
    switch (arg0) {
    case 0x2E:
        offx = -0x100;
        dir = 2;
        break;
    case 0x2F:
        offz = -0x100;
        dir = 1;
        break;
    case 0x30:
        offx = 0x100;
        dir = 2;
        break;
    case 0x31:
        offz = 0x100;
        dir = 1;
        break;
    case 0x32:
        offx = offz = -0x100;
        if (offz + 0x40 < arg2->x) goto L1;
        if (arg2->x < offz - 0x40) goto L1;
        if (offx + 0x40 < arg2->z) goto L1;
        if (arg2->z < offx - 0x40) goto L1;
        dir = 3;
        break;
    L1:
        dir = (arg2->z > arg2->x) ? 1 : 2;
        break;
    case 0x33:
        offz = -0x100;
        offx = 0x100;
        if (offz + 0x40 < arg2->x) goto L2;
        if (arg2->x < offz - 0x40) goto L2;
        if (offx + 0x40 < arg2->z) goto L2;
        if (arg2->z < offx - 0x40) goto L2;
        dir = 3;
        break;
    L2:
        dir = (-arg2->x < arg2->z) ? 2 : 1;
        break;
    case 0x34:
        offx = offz = 0x100;
        if (offz + 0x40 < arg2->x) goto L3;
        if (arg2->x < offz - 0x40) goto L3;
        if (offx + 0x40 < arg2->z) goto L3;
        if (arg2->z < offx - 0x40) goto L3;
        dir = 3;
        break;
    L3:
        dir = (arg2->z > arg2->x) ? 2 : 1;
        break;
    case 0x35:
        offz = 0x100;
        offx = -0x100;
        if (offz + 0x40 < arg2->x) goto L4;
        if (arg2->x < offz - 0x40) goto L4;
        if (offx + 0x40 < arg2->z) goto L4;
        if (arg2->z < offx - 0x40) goto L4;
        dir = 3;
        break;
    L4:
        dir = (-arg2->x < arg2->z) ? 1 : 2;
        break;
    }
    if (dir == 1) {
        if (offz + 0x40 < arg2->x) {
            goto fail;
        }
        if (arg2->x < offz - 0x40) {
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
        if (offx + 0x40 < arg2->z) {
            goto fail;
        }
        if (arg2->z < offx - 0x40) {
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
