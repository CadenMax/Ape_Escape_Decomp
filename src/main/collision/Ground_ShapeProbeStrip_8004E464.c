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

// D_800AF260_groundShapes shapes 3-6, 0x2A-0x2D (0x4A-0x4D fall through): 0x80-wide strips along x or z (or both near the centre) at height size[1]; solid only while Game.queryMode == 1 (probe)
s32 Ground_ShapeProbeStrip_8004E464(s16 shape, Box *size, Pos *pos, s32 *out) {
    s16 dir;
    s32 x;
    s32 z;

    *out = 0;
    if (D_800EC410_game.queryMode != 1) {
    fail:
        return 0;
    }
    if (shape == 3 || shape == 5) {
        dir = 2;
    } else if (shape == 6 || shape == 4) {
        dir = 1;
    } else {
        x = pos->x;
        if (x < 0) {
            x = -x;
        }
        if (x < 0x41) {
            z = pos->z;
            if (z < 0) {
                z = -z;
            }
            if (z < 0x41) {
                dir = 3;
                goto check;
            }
        }
        switch (shape) {
        case 0x2A:
            dir = (pos->z > pos->x) ? 1 : 2;
            break;
        case 0x2B:
            dir = (-pos->x < pos->z) ? 2 : 1;
            break;
        case 0x2C:
            dir = (pos->z > pos->x) ? 2 : 1;
            break;
        case 0x2D:
            dir = (-pos->x < pos->z) ? 1 : 2;
            break;
        }
    }
check:
    if (dir == 1) {
        if ((u32)(pos->x + 0x40) >= 0x81U) {
            goto fail;
        }
        if (size->sizeZ < pos->z) {
            goto fail;
        }
        if (pos->z >= -size->sizeZ) {
            goto ok;
        }
        goto fail;
    } else if (dir == 2) {
        if ((u32)(pos->z + 0x40) >= 0x81U) {
            goto fail;
        }
        if (size->sizeX < pos->x) {
            goto fail;
        }
        if (pos->x < -size->sizeX) {
            goto fail;
        }
    }
ok:
    *out = size->sizeY;
    return 1;
}
