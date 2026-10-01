#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
} Trip;

typedef struct {
    Trip t[2];
    u8 pad[2];
} Row;

typedef struct {
    u8 pad0[0x8F8];
    u8 unk8F8[4][11];
    u8 pad[0x85DC - 0x8F8 - 44];
    u8 unk85DC;
    u8 pad85DD[0x85EC - 0x85DD];
    Row *unk85EC;
} Obj;

u8 Banana_GameArmDirDistance_80105FE8(Obj *o, s32 i, s32 dir) {
    u8 n = 0;
    s8 target = o->unk85EC[o->unk85DC].t[i].unk2;
    s8 cur = o->unk8F8[i][10];

    while (cur != target) {
        cur += dir;
        n++;
        if (dir < 0) {
            if (cur <= 0) cur = 8;
        } else {
            if (cur >= 9) cur = 1;
        }
        if (n >= 8) break;
    }
    return n;
}
