#include "ctx.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    u8 unkB;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 pad12[2];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
} Struct800BF060;

extern Struct800BF060 D_800BF060_items[];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void Items_Spawn_80083914(u8 type, SVECTOR *pos, s32 mode, s32 slot) {
    Struct800BF060 *e;
    s32 i;

    i = 0x1F;
    e = D_800BF060_items;
    for (; i >= 0; i--, e++) {
        if (slot >= 0) {
            e = &D_800BF060_items[slot];
        } else if (e->unkA != 0) {
            continue;
        }
        e->unkA = type;
        e->unk15 = 0;
        e->unk0 = 0;
        e->unkB = ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F;
        e->unk14 = 0;
        e->unk17 = 0;
        switch (mode) {
        case 0:
        default:
            e->unk4 = pos->vx;
            e->unk6 = pos->vy;
            e->unk8 = pos->vz;
            e->unk10 = 0;
            e->unkE = 0;
            e->unkC = 0;
            e->unk14 = 1;
            break;
        case 1:
            e->unk4 = pos->vx + func_8002FC40(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0) / 16;
            e->unk6 = pos->vy;
            e->unk8 = pos->vz + func_8002FB70(((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 4) & 0xFF0) / 16;
            e->unkE = 0xC;
            e->unk10 = 0;
            e->unkC = 0;
            break;
        case 2:
            e->unk4 = pos->vx;
            e->unk6 = pos->vy;
            e->unk8 = pos->vz;
            e->unk10 = 0;
            e->unkC = 0;
            e->unkE = -0x3E;
            break;
        case 3:
            e->unk4 = pos->vx;
            e->unk6 = pos->vy;
            e->unk8 = pos->vz;
            e->unkC = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F) - 0x10;
            e->unk10 = (((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) & 0x1F) - 0x10;
            e->unkE = -0x1F - (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F);
            break;
        }
        return;
    }
}
