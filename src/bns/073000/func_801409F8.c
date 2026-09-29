#include "ctx.h"

typedef struct EntA {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    s16 unk06;
    u16 unk08;
    u8  pad0A[0xE];
    u16 unk18;
    u8  pad1A[0xA];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8  pad2A[0xE];
} EntA;

typedef struct EntB {
    u8  pad00[6];
    s16 unk06;
    u8  pad08[0x10];
} EntB;

typedef struct EntC {
    u8  pad00[0x1C];
    s32 unk1C;
} EntC;

typedef struct Entity {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
} Entity;

typedef struct Ctx {
    u8   pad0000[0x8214];
    EntA *unk8214;
    u8   pad8218[0x10];
    EntB *unk8228;
} Ctx;

extern Ctx D_800EC410;
extern EntC *D_800B4E24;

extern void func_8002FCE0(SVECTOR *arg0, s32 arg1);
extern void Sound_PlaySE_800878D0(s32);

s32 func_801409F8(Entity *arg0) {
    SVECTOR sp10;
    EntA *e;
    EntB *b;

    e = &D_800EC410.unk8214[arg0->unk04];
    switch (arg0->unk02) {
    case 4:
        b = D_800EC410.unk8228 + arg0->unk12;
        if (b->unk06 != 0) {
            arg0->unk02 = 5;
        }
        break;
    case 5:
        arg0->unk06 += arg0->unk08;
        if ((s16)arg0->unk06 == arg0->unk08 * 3) {
            Sound_PlaySE_800878D0(0xB7);
        }
        if ((s16)arg0->unk06 > 0x400) {
            arg0->unk06 = 0x400;
            arg0->unk02 = 1;
            e->unk00 = e->unk24 - e->unk06 + 0x40;
            e->unk08 = e->unk08 + e->unk06 * 2;
            e->unk06 = 0x40;
            e->unk18 &= 0x7FFF;
        }
        sp10.vx = sp10.vy = 0;
        sp10.vz = -arg0->unk06;
        if (arg0->unk0C >= 0) {
            func_8002FCE0(&sp10, D_800B4E24[arg0->unk0C].unk1C);
        }
        break;
    case 3:
        break;
    }
    return 0;
}
