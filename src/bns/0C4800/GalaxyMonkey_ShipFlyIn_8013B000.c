#include "ctx.h"

typedef struct {
    u8 unk0[0xD];
    u8 unkD;
    u8 unkE;
    u8 unkF[0x29];
} StructA;

typedef struct {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x1C];
    s16 unk4C;
    u8 unk4E[0x12];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s32 unk70;
} StructB;

extern StructA D_8013FC48[];
extern StructB D_8013FDB0[];

extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void GalaxyMonkey_DrawShip_8013AF54(StructB *);

void GalaxyMonkey_ShipFlyIn_8013B000(s32 arg0) {
    StructA *a;
    StructB *b;
    s32 old;
    s32 val;
    s32 delta;

    a = &D_8013FC48[arg0];
    b = &D_8013FDB0[arg0];

    switch (a->unkE) {
    case 0:
        old = b->unk24;
        val = Math_StepToward_800463C4(old, 0, 0x10);
        if (old == val) {
            a->unkE = 1;
        }
        b->unk24 = val;
        break;
    case 1:
        delta = 0x200;
        if (arg0 == 0) {
            delta = -0x200;
        }
        b->unk24 = Math_StepToward_800463C4(b->unk24, delta, 0x10);
        b->unk28 = Math_StepToward_800463C4(b->unk28, 0x3D8, 0x10);
        b->unk2C = Math_StepToward_800463C4(b->unk2C, 0xA40, 0x10);
        b->unk60 = Math_StepToward_800463C4(b->unk60, 0, 0x3F);
        b->unk62 = Math_StepToward_800463C4(b->unk62, -0x1000, 0x3F);
        b->unk64 = Math_StepToward_800463C4(b->unk64, 0, 0x3F);
        b->unk68 = Math_StepToward_800463C4(b->unk68, 0, 0x3F);
        b->unk6A = Math_StepToward_800463C4(b->unk6A, 0, 0x3F);
        b->unk6C = Math_StepToward_800463C4(b->unk6C, 0x1000, 0x3F);
        if (b->unk2C == 0xA40) {
            a->unkD = 3;
            b->unk4C = 0xB4;
        }
        break;
    default:
        return;
    }
    GalaxyMonkey_DrawShip_8013AF54(b);
}
