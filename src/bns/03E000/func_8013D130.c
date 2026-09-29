#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x7E];
    u8 unk7E;
    u8 pad7F[0x1B];
    s16 unk9A;
    s32 unk9C;
    u8 padA0[0x2B];
    s8 unkCB;
    u8 padCC[0x14];
    u32 unkE0;
} Entity;

extern s16 D_800E78A0;
extern Entity D_800E6A20_zako[];

Entity *func_8013D130(Entity *arg0, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < D_800E78A0; i++) {
        if (arg0->unkCB == i) continue;
        if (D_800E6A20_zako[i].unk7E != arg1) continue;
        if (((D_800E6A20_zako[i].unkE0 >> 4) & 1) != arg2) continue;
        if (D_800E6A20_zako[i].unk9A != arg0->unk9A) continue;
        if (D_800E6A20_zako[i].unk9C != arg0->unk9C) continue;
        return &D_800E6A20_zako[i];
    }
    return 0;
}
