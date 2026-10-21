#include "ctx.h"
#include "game.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct10;

typedef struct {
    s16 sizeX;                          // half-width
    s16 sizeY;                          // height (size[1])
    s16 sizeZ;                          // half-depth
} Struct6;

extern Game D_800EC410_game;
extern Struct10 D_800A4ED0_diagonalOrients;
extern s32 Collision_DiagonalDistance_80077518(s32, VECTOR *, SVECTOR *, void *);

// D_800AF260_groundShapes shapes 0x37-0x3A: inside the box and |Collision_DiagonalDistance(shape | D_800A4ED0_diagonalOrients[shape - 0x37])| <= 0x40 -> height size[1]; only while Game.queryMode == 1 (probe)
s32 Ground_ShapeProbeDiagonal_8004E918(s16 shape, Struct6 *box, VECTOR *pos, s32 *height) {
    s32 orients[4];
    u8 foot[16];
    SVECTOR origin;
    u8 *p;
    s32 dist;

    *(Struct10 *)orients = D_800A4ED0_diagonalOrients;
    p = (u8 *)orients;
    *height = 0;

    if (D_800EC410_game.queryMode == 1) {
        if (pos->vx < -box->sizeX) {
            return 0;
        }

        if (box->sizeX < pos->vx) {
            return 0;
        }

        if (pos->vz < -box->sizeZ) {
            return 0;
        }

        if (box->sizeZ < pos->vz) {
            return 0;
        }

        {
            s32 a;
            s32 idx;
            s32 *q;
            a = shape << 16;

            if (pos) {
                a >>= 16;
            } else {
                a >>= 16;
            }

            idx = a - 0x37;
            q = (s32 *)(p + idx * 4);
            origin.vz = 0;
            origin.vy = 0;
            origin.vx = 0;
            dist = Collision_DiagonalDistance_80077518(a | *q, pos, &origin, foot);
        }

        if (dist < 0) {
            dist = -dist;
        }

        if (dist < 0x41) {
            *height = box->sizeY;
            return 1;
        }
    }

    return 0;
}
