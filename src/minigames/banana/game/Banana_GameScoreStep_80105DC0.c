#include "ctx.h"

typedef struct {
    u8 tgt;
    u8 mode;
    u8 x;
} Trip;

typedef struct {
    u8 b0;
    u8 flag;
    Trip t[2];
} Row;

typedef struct {
    u8 pad0[0x85DC];
    u8 unk85DC;
    u8 pad85DD[3];
    u8 unk85E0;
    u8 unk85E1[2];
    u8 match[2];
    u8 pad85E5[3];
    s16 pointLast;
    u8 pad85EA[2];
    Row *unk85EC;
} Obj;

extern s8 D_801163B0_posePenalty[];
extern s8 D_801163BC_turnPenalty[];
extern u8 Banana_GameArmDirDistance_80105FE8(Obj *, s32, s32);

void Banana_GameScoreStep_80105DC0(Obj *o) {
    s32 i;

    o->pointLast = 100;
    if (o->unk85EC[o->unk85DC].flag != 0 && o->unk85E0 == 0) {
        o->pointLast = 80;
    }
    for (i = 0; i < 2; i++) {
        if (((u8 *)o + i)[0x85E1] != 0) {
            continue;
        }
        switch (o->unk85EC[o->unk85DC].t[i].mode) {
        case 0:
            if (((u8 *)o + i)[0x85E3] & 3) {
                break;
            }
            goto penalty;
        case 1:
            if (!(((u8 *)o + i)[0x85E3] & 4) || o->unk85EC[o->unk85DC].t[i].tgt == 0) {
                goto penalty;
            }
            o->pointLast -= D_801163B0_posePenalty[Banana_GameArmDirDistance_80105FE8(o, i, 1)];
            break;
        case 2:
            if (!(((u8 *)o + i)[0x85E3] & 4)) {
                goto penalty;
            }
            o->pointLast -= D_801163BC_turnPenalty[Banana_GameArmDirDistance_80105FE8(o, i, -1)];
            break;
        case 3:
            if (((u8 *)o + i)[0x85E3] & 4) {
                goto c3;
            }
        penalty:
            o->pointLast -= 50;
            break;
        c3:
            o->pointLast -= D_801163BC_turnPenalty[Banana_GameArmDirDistance_80105FE8(o, i, 1)];
            break;
        }
    }
    if (o->pointLast < 0) {
        o->pointLast = 0;
    }
}
