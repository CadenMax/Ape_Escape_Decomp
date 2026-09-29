#include "ctx.h"

typedef struct Unk8013D88 {
    u16 unk00;
    u16 unk02;
} Unk8013D88;

typedef struct Unk8013D738 {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    u8 pad46[0x5C - 0x46];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    Unk8013D88 *unk88;
    u8 pad8C[0x9A - 0x8C];
    s16 unk9A;
    u8 pad9C[0x9E - 0x9C];
    s16 unk9E;
    u8 padA0[0xA6 - 0xA0];
    s16 unkA6;
    u8 padA8[0xC8 - 0xA8];
    u8 unkC8;
    u8 unkC9;
    u8 padCA[0xE0 - 0xCA];
    u32 unkE0;
} Unk8013D738;

extern s32 D_800EC2C8;

extern void func_8013D684(void);
extern void func_80058154(Unk8013D738 *, s16);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8013D4D8(Unk8013D738 *);
extern void func_80056258(Unk8013D738 *, s16, s16, s16, s32);
extern s32 func_8005656C(Unk8013D738 *, s32, s32, s32, s32);
extern void Obj_Countdown_800558AC(Unk8013D738 *, s32);
extern void func_8013D374(Unk8013D738 *);
extern void func_800570F4(Unk8013D738 *, s32);
extern void func_8013D43C(Unk8013D738 *);
extern void func_8013D538(Unk8013D738 *);
extern void func_8013D62C(Unk8013D738 *);

void func_8013D738(Unk8013D738 *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013D684();
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x800) != 0) {
        arg0->unkC8 = 5;
    } else {
        arg0->unkC8 = 0;
    }

    switch (arg0->unk80) {
    case 1:
        func_8013D4D8(arg0);
        func_80056258(arg0, arg0->unk9A, arg0->unk9E, arg0->unkA6, 6);
        if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, 0x400) != 0) {
            return;
        }
        if ((((D_800EC2C8 - arg0->unk28) < 0) ? (arg0->unk28 - D_800EC2C8) : (D_800EC2C8 - arg0->unk28)) < 0x200) {
            arg0->unk80 = 2;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[1].unk00;
            Obj_Countdown_800558AC(arg0, 0x46);
            func_8013D374(arg0);
            arg0->unkE0 |= 0x2000;
        }
        break;
    case 2:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk02);
        if (arg0->unkC9 != 0) {
            arg0->unkC9 = arg0->unkC9 - 1;
        } else {
            func_8013D43C(arg0);
        }
        func_8013D538(arg0);
        func_8013D62C(arg0);
        func_8013D4D8(arg0);
        break;
    }
}
