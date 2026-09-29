#include "ctx.h"

typedef struct Unk8013E5C0 {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x7C - 0x2C];
    s8 unk7C;
    u8 pad7D[0x8F - 0x7D];
    u8 unk8F;
    u8 pad90[0xC8 - 0x90];
    s8 unkC8;
} Unk8013E5C0;

typedef struct Unk80141788 {
    u8 pad00[0x5C];
    u16 unk5C;
} Unk80141788;

extern Unk80141788 D_80141788;

extern s32 func_8008850C(s32, s32, void *);
extern void func_800881F8(s32);
extern void Obj_PlaySE_80055424(Unk8013E5C0 *, s32);
extern void func_8013E4D8(Unk8013E5C0 *, s32);
extern void func_80051DEC(Unk8013E5C0 *);
extern s32 Obj_Countdown_800558AC(Unk8013E5C0 *, s32);

s32 func_8013E5C0(Unk8013E5C0 *arg0) {
    Unk80141788 *p = &D_80141788;
    u16 temp;

    switch (arg0->unk8F) {
    case 0:
        temp = p->unk5C + 1;
        p->unk5C = temp;
        if (temp == 1) {
            arg0->unk7C = func_8008850C(0x70AE, 0x1000, &arg0->unk24);
        } else if (temp == 0x18) {
            func_800881F8(arg0->unk7C);
            Obj_PlaySE_80055424(arg0, 0x5C);
        }
        if (p->unk5C < 0x14) {
            func_8013E4D8(arg0, 0);
        } else {
            func_8013E4D8(arg0, 1);
        }
        if (p->unk5C >= 0x27) {
            arg0->unkC8 = 0xA;
            arg0->unk8F = 1;
            arg0->unk7C = func_8008850C(0x70AE, 0x1000, &arg0->unk24);
            func_80051DEC(arg0);
            Obj_Countdown_800558AC(arg0, 0xD);
        }
        return 0;
    case 1:
        func_8013E4D8(arg0, 1);
        arg0->unk28 -= 8;
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_800881F8(arg0->unk7C);
            arg0->unk8F = 2;
        }
        return 0;
    case 2:
        if (p->unk5C >= 0x37) {
            return 1;
        }
        temp = p->unk5C + 1;
        p->unk5C = temp;
        if (temp == 0x18) {
            Obj_PlaySE_80055424(arg0, 0x5E);
        }
        return 0;
    }
    return 0;
}
