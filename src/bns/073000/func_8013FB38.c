#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x7E];
    u8 unk7E;
    u8 pad7F[0x9A - 0x7F];
    s16 unk9A;
    s32 unk9C;
    u8 padA0[0xCB - 0xA0];
    s8 unkCB;
    u8 padCC[0xE0 - 0xCC];
    u32 unkE0;
} Entity;

extern s16 D_800E78A0;
extern Entity D_800E6A20_zako[];

Entity *func_8013FB38(Entity *arg0, s32 arg1, s32 arg2) {
    s32 i;
    Entity *p;

    for (i = 0; i < D_800E78A0; i++) {
        p = &D_800E6A20_zako[i];
        if (arg0->unkCB == i) continue;
        if (p->unk7E != arg1) continue;
        if (((p->unkE0 >> 4) & 1) != arg2) continue;
        if (p->unk9A != arg0->unk9A) continue;
        if (p->unk9C != arg0->unk9C) continue;
        return p;
    }
    return 0;
}
