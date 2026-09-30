#include "ctx.h"

typedef struct Elem {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[0x12];
    s32 unk70;
    u8 pad74[0xE];
    u8 unk82;
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    u8 unk94;
    u8 pad95[3];
} Elem;

extern u16 D_800AE9D0_rand1;
extern Elem D_80143AF0_drones[];

void TVTower_Boss_LaunchDrones_8013F6EC(SVECTOR *arg0) {
    Elem *p;
    s32 i;
    s32 type;

    type = 0;
    p = D_80143AF0_drones;
    for (i = 0; i < 4; i++, p++) {
        p->unk84 = 1;
        p->unk87 = i * 30;
        p->unk70 = 0;
        p->unk24 = arg0->vx;
        p->unk28 = arg0->vy;
        p->unk2C = arg0->vz;
        p->unk92 = 0;
        p->unk90 = 0;
        p->unk85 = 0;
        p->unk8E = 0;
        p->unk83 = type;
        p->unk94 = 2;
        switch (type) {
        case 0:
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk88 = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x20;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk88 = 0;
            p->unk8A = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x20;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk8A = 0;
            p->unk8C = -12 - ((D_800AE9D0_rand1 >> 8) & 0xF);
            p->unk86 = 0xFF;
            break;
        case 1:
            p->unk86 = 0xF0;
            p->unk82 = 0;
            p->unk88 = 0;
            p->unk8A = 7;
            p->unk8C = -0x18;
            break;
        }
        p->unk5C = 0;
        type = 1;
    }
}
