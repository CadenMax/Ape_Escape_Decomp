#include "ctx.h"
#include "game.h"

typedef struct {
    s16 sizeX;                          // half-width
    s16 sizeY;                          // height (size[1])
    s16 sizeZ;                          // half-depth
} Box;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos;

extern Game D_800EC410_game;

// D_800AF260_groundShapes shapes 0x2E-0x35: like Ground_ShapeProbeStrip_8004E464 but the strip or corner is offset 0x100 from the centre; solid only while Game.queryMode == 1 (probe)
s32 Ground_ShapeProbeStripOffset_8004E65C(s16 shape, Box *box, Pos *pos, s32 *height) {
    s16 dir;
    s16 offx;
    s16 offz;

    *height = 0;
    if (D_800EC410_game.queryMode != 1) {
    fail:
        return 0;
    }
    switch (shape) {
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
        if (offz + 0x40 < pos->x) goto L1;
        if (pos->x < offz - 0x40) goto L1;
        if (offx + 0x40 < pos->z) goto L1;
        if (pos->z < offx - 0x40) goto L1;
        dir = 3;
        break;
    L1:
        dir = (pos->z > pos->x) ? 1 : 2;
        break;
    case 0x33:
        offz = -0x100;
        offx = 0x100;
        if (offz + 0x40 < pos->x) goto L2;
        if (pos->x < offz - 0x40) goto L2;
        if (offx + 0x40 < pos->z) goto L2;
        if (pos->z < offx - 0x40) goto L2;
        dir = 3;
        break;
    L2:
        dir = (-pos->x < pos->z) ? 2 : 1;
        break;
    case 0x34:
        offx = offz = 0x100;
        if (offz + 0x40 < pos->x) goto L3;
        if (pos->x < offz - 0x40) goto L3;
        if (offx + 0x40 < pos->z) goto L3;
        if (pos->z < offx - 0x40) goto L3;
        dir = 3;
        break;
    L3:
        dir = (pos->z > pos->x) ? 2 : 1;
        break;
    case 0x35:
        offz = 0x100;
        offx = -0x100;
        if (offz + 0x40 < pos->x) goto L4;
        if (pos->x < offz - 0x40) goto L4;
        if (offx + 0x40 < pos->z) goto L4;
        if (pos->z < offx - 0x40) goto L4;
        dir = 3;
        break;
    L4:
        dir = (-pos->x < pos->z) ? 1 : 2;
        break;
    }
    if (dir == 1) {
        if (offz + 0x40 < pos->x) {
            goto fail;
        }
        if (pos->x < offz - 0x40) {
            goto fail;
        }
        if (box->sizeZ < pos->z) {
            goto fail;
        }
        if (pos->z >= -box->sizeZ) {
            goto ok;
        }
        goto fail;
    } else if (dir == 2) {
        if (offx + 0x40 < pos->z) {
            goto fail;
        }
        if (pos->z < offx - 0x40) {
            goto fail;
        }
        if (box->sizeX < pos->x) {
            goto fail;
        }
        if (pos->x < -box->sizeX) {
            goto fail;
        }
    }
ok:
    *height = box->sizeY;
    return 1;
}
