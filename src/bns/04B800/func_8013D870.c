#include "ctx.h"

typedef struct Unk8013D870 {
    u8 pad0[0x80];
    s8 unk80;
    u8 unk81;
} Unk8013D870;

typedef union UnkWord {
    u32 w;
    u16 h;
} UnkWord;

typedef struct UnkD_80140B80 {
    u8 pad0[0x2C];
    UnkWord unk2C;
} UnkD_80140B80;

extern UnkD_80140B80 D_80140B80;

extern s32 func_800721D0(s32);
extern s32 func_800525C0(Unk8013D870 *, s32);
extern void func_8013D16C(Unk8013D870 *);
extern void Obj_PlaySE_80055424(Unk8013D870 *, s32);
extern void func_8013D81C(Unk8013D870 *);
extern void Obj_Countdown_800558AC(Unk8013D870 *, s32);

void func_8013D870(Unk8013D870 *arg0) {
    if (arg0->unk81 != 0) {
        UnkD_80140B80 *p = &D_80140B80;

        if ((p->unk2C.w >> 0x1C) == 0xB) {
            if (func_800525C0(arg0, func_800721D0(p->unk2C.h & 0xFFF)) != 0) {
                func_8013D16C(arg0);
                Obj_PlaySE_80055424(arg0, 0x4D);
                func_8013D81C(arg0);
                return;
            }
            arg0->unk80 = 4;
            Obj_Countdown_800558AC(arg0, 0x1E);
            Obj_PlaySE_80055424(arg0, 0x6A);
        }
    }
}
