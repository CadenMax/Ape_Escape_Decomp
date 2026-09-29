#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u16 unk18;
    u16 unk1A;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} Struct80091060;

typedef struct {
    s8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} StructEC2A0;

typedef struct {
    s8 pad0[0x8214];
    Struct80091060 *unk8214;
} StructEC410;

typedef struct {
    s8 pad0[4];
    s16 unk4;
} StructArg80091060;

extern StructEC2A0 D_800EC2A0_player;
extern StructEC410 D_800EC410;
extern void func_8009B490(s32);

s32 func_80091060(StructArg80091060 *arg0) {
    Struct80091060 *e;
    s32 dx;
    s32 dz;
    s32 r;
    s32 y;

    e = &D_800EC410.unk8214[arg0->unk4];
    if (e->unk18 & 0x8000) {
        return 0;
    }
    dx = e->unk0 - D_800EC2A0_player.unk24;
    dz = e->unk4 - D_800EC2A0_player.unk2C;
    r = e->unk6;
    if (((dx * dx) + (dz * dz)) >= (r * r)) {
        return 0;
    }
    y = e->unk2;
    if (D_800EC2A0_player.unk28 < (y - e->unk8)) {
        return 0;
    }
    if (y < D_800EC2A0_player.unk28) {
        return 0;
    }
    func_8009B490(0);
    return 0;
}
