#include "ctx.h"
#include "game.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct10;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct6;

extern Game D_800EC410_game;
extern Struct10 D_800A4ED0;
extern s32 Collision_DiagonalDistance_80077518(s32, VECTOR *, SVECTOR *, void *);

// // D_800AF260_groundShapes shapes 0x37-0x3A: inside the box and |Collision_DiagonalDistance(shape | D_800A4ED0[shape - 0x37])| <= 0x40 -> height size[1]; only while Game.queryMode == 1 (probe)
s32 Ground_ShapeProbeDiagonal_8004E918(s16 arg0, Struct6 *arg1, VECTOR *arg2, s32 *arg3) {
    s32 sp10[4];
    u8 sp20[16];
    SVECTOR sp30;
    u8 *p;
    s32 r;

    *(Struct10 *)sp10 = D_800A4ED0;
    p = (u8 *)sp10;
    *arg3 = 0;
    if (D_800EC410_game.queryMode == 1) {
        if (arg2->vx < -arg1->unk0) {
            return 0;
        }
        if (arg1->unk0 < arg2->vx) {
            return 0;
        }
        if (arg2->vz < -arg1->unk4) {
            return 0;
        }
        if (arg1->unk4 < arg2->vz) {
            return 0;
        }
        {
            s32 a;
            s32 idx;
            s32 *q;
            a = arg0 << 16;
            if (arg2) {
                a >>= 16;
            } else {
                a >>= 16;
            }
            idx = a - 0x37;
            q = (s32 *)(p + idx * 4);
            sp30.vz = 0;
            sp30.vy = 0;
            sp30.vx = 0;
            r = Collision_DiagonalDistance_80077518(a | *q, arg2, &sp30, sp20);
        }
        if (r < 0) {
            r = -r;
        }
        if (r < 0x41) {
            *arg3 = arg1->unk2;
            return 1;
        }
    }
    return 0;
}
