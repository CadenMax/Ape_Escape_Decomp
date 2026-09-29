#include "ctx.h"

typedef struct Unk8013D5A4 {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    u16 *unk88;
} Unk8013D5A4;

extern void func_800553EC(Unk8013D5A4 *, s32);
extern void Obj_PlaySE_80055424(Unk8013D5A4 *, s32);

void func_8013D5A4(Unk8013D5A4 *arg0) {
    u16 *ptr;
    s32 diff;

    if (arg0->unk7F < 2) {
        func_800553EC(arg0, 0);
        ptr = (u16 *)((s32)arg0->unk7F * 4 + (s32)arg0->unk88);
        diff = arg0->unk5C - ptr[0];
        if (diff == 5) {
            Obj_PlaySE_80055424(arg0, 0xAC);
        } else if (diff == ((s32)(ptr[1] - ptr[0]) / 2) + 5) {
            Obj_PlaySE_80055424(arg0, 0xAD);
        }
    }
}
