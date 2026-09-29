#include "ctx.h"

typedef struct Unk8013ED7C {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[8];
    u16 *unk88;
} Unk8013ED7C;

extern void Obj_PlaySE_80055424(Unk8013ED7C *, int);
extern void func_8013EC78(Unk8013ED7C *, s16, s16, int, int);

void func_8013ED7C(Unk8013ED7C *arg0) {
    s16 temp;

    temp = arg0->unk5C - arg0->unk88[arg0->unk7F * 2];
    if (temp < 5) {
        if (temp == 1) {
            Obj_PlaySE_80055424(arg0, 0x82);
        }
        func_8013EC78(arg0, (s16)((temp * 0x32) + 0x104), (s16)(0x190 - (temp * 0xA)), -0x14, 5);
    }
}
