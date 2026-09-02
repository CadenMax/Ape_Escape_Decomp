#include "ctx.h"

typedef struct SubD8AC {
    u8 pad0[0x10];
    u16 unk10;
} SubD8AC;

typedef struct ObjD8AC {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    SubD8AC *unk88;
    u8 pad8C[0xE0 - 0x8C];
    u32 unkE0;
} ObjD8AC;

extern s32 func_8013D648(ObjD8AC *, s32, s32);
extern void func_8013D7D4(ObjD8AC *);
extern void func_8013D7B4(ObjD8AC *, s32);
extern void func_800584E8(ObjD8AC *, s32, s32);

void func_8013D8AC(ObjD8AC *arg0) {
    s32 temp;
    u32 flags;
    s32 val;

    temp = func_8013D648(arg0, 0x600, 1);
    if (temp & 1) {
        func_8013D7D4(arg0);
        func_8013D7B4(arg0, 0);
        return;
    }
    if (temp & 2) {
        arg0->unk80 = 6;
        arg0->unk7F = 4;
        flags = arg0->unkE0;
        val = arg0->unk88->unk10;
        arg0->unkE0 = (flags & ~0x40) | ((((flags >> 6) & 1) ^ 1) << 6);
        arg0->unk5C = val;
        func_800584E8(arg0, 0, val);
        func_8013D7B4(arg0, 1);
    }
}
