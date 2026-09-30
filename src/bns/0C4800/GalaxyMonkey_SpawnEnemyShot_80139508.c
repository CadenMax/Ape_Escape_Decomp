#include "ctx.h"

typedef struct Vec2 {
    s16 x;
    s16 y;
} Vec2;

typedef union Vec2U {
    s32 w;
    Vec2 v;
} Vec2U;

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8  unk6;
    u8  unk7;
    Vec2U unk8;
} Entry;

extern s32 D_8013F430;
extern Entry *D_8013FD24;

void GalaxyMonkey_SpawnEnemyShot_80139508(u16 *arg0, Vec2 *arg1, s8 arg2) {
    Entry *p;
    s32 i;
    s32 n;

    p = D_8013FD24;
    n = (D_8013F430 * 32) / 100;
    if (n > 32) {
        n = 32;
    }
    for (i = 0; i < n; i++, p++) {
        if (p->unk7 == 0) {
            p->unk8.w = *(s32 *)arg1;
            p->unk7 = 1;
            p->unk6 = arg2;
            p->unk0 = arg0[0];
            p->unk2 = arg0[2];
            p->unk4 = 0xA40;
            p->unk8.v.x = arg1->x;
            p->unk8.v.y = arg1->y;
            if (arg1->x == 0 && arg1->y == 0) {
                p->unk8.v.y = 0x1000;
            }
            return;
        }
    }
}
