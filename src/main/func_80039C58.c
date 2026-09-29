#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x78 - 0x30];
    u8 unk78;
    u8 pad79[0xD5 - 0x79];
    u8 unkD5;
    u8 padD6[0x14C - 0xD6];
    s32 unk14C;
    s16 unk150;
} Monkey;

typedef struct {
    u32 unk0;
    u32 unk4;
} StructAEA20;

extern Monkey *D_800B4DC8_curMonkey;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];
extern MATRIX D_800F47F0[];

extern s32 func_80039BB0(void);
extern s32 func_80033CA0(void);
extern s32 func_80033B30(void);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_8006AC50(SVECTOR *, s32, s32);

void func_80039C58(void) {
    SVECTOR v;
    s32 r;
    s32 a;
    s32 b;

    r = func_80039BB0();
    if (D_800B4DC8_curMonkey->unk14C != r) {
        D_800B4DC8_curMonkey->unk150 = 10;
    }
    D_800B4DC8_curMonkey->unk14C = r;
    switch (r) {
    case 0x1C0:
        a = 1;
        break;
    case 0x380:
        a = 2;
        break;
    case 0:
    default:
        a = 0;
        break;
    }
    if (D_800B4DC8_curMonkey->unk150 > 0 || ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 3) & 1)) {
        b = 1;
    } else if (func_80033CA0() != 0 || func_80033B30() != 0) {
        b = 1;
    } else {
        b = 0;
    }
    switch (D_800B4DC8_curMonkey->unkD5) {
    case 0:
    case 1:
    case 2:
        v.vx = 0;
        v.vy = 100;
        v.vz = 0;
        func_800300D0(&D_800F47F0[6], &v, &v);
        v.vx += D_800F47F0[6].t[0];
        v.vy += D_800F47F0[6].t[1] + 0xDC;
        v.vz += D_800F47F0[6].t[2];
        break;
    case 3:
        v.vx = D_800B4DC8_curMonkey->unk24;
        v.vy = D_800B4DC8_curMonkey->unk28 + 10;
        v.vz = D_800B4DC8_curMonkey->unk2C;
        break;
    default:
        v.vx = D_800B4DC8_curMonkey->unk24;
        v.vy = D_800B4DC8_curMonkey->unk28;
        v.vz = D_800B4DC8_curMonkey->unk2C;
        break;
    }
    func_8006AC50(&v, a, b);
    D_800B4DC8_curMonkey->unk150--;
}
