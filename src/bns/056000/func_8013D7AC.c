#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
    u8 pad66[0x19];
    u8 unk7F;
} Obj;

extern u32 D_800EC410;
extern u16 D_800AE9D2;
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void func_8013D7AC(Obj *o, SVECTOR *pos) {
    SVECTOR v;
    s32 n;
    s16 t;

    if (o->unk7F == 2) {
        n = 15;
    } else if (o->unk7F == 4) {
        n = 60;
    } else {
        n = 30;
    }
    if (D_800EC410 % n < 5) {
        D_800AE9D2 = D_800AE9D2 * 5 + 1;
        t = pos->vx + ((o->unk60 * 75) >> 11) - 10;
        v.vx = t + (((u32)(D_800AE9D2 >> 8) * 5) >> 6);
        D_800AE9D2 = D_800AE9D2 * 5 + 1;
        v.vy = (((u32)(D_800AE9D2 >> 8) * 5) >> 6) + 40 + pos->vy;
        D_800AE9D2 = D_800AE9D2 * 5 + 1;
        t = pos->vz + ((o->unk64 * 75) >> 11) - 10;
        v.vz = t + (((u32)(D_800AE9D2 >> 8) * 5) >> 6);
        Effect_Spawn_80069918(4, &v);
    }
}
