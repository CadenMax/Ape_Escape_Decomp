#include "ctx.h"

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u32 unk4;
} UnkStruct;

extern UnkStruct *D_800B4D00;
extern u32 D_800B4D08[];

s32 func_80014364(s32 arg0) {
    u32 off;
    u32 mask;
    UnkStruct *s;

    off = (arg0 & 0xFFFF) << 2;
    s = D_800B4D00;
    __asm__("lui %0, %%hi(D_800B4D08)\n\taddu %0, %0, %1\n\tlw %0, %%lo(D_800B4D08)(%0)" : "=&r"(mask) : "r"(off));
    s->unk4 &= ~mask;
    return 1;
}
