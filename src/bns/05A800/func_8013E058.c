#include "ctx.h"

typedef union UnkWord {
    u32 w;
    u16 h;
} UnkWord;

typedef struct Obj {
    u8 pad0[0x50];
    UnkWord unk50;
    u8 pad54[0x5C - 0x54];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0x88 - 0x82];
    u16 *unk88;
} Obj;

extern s32 func_800721D0(s32);
extern void func_80051E54(Obj *);
extern s32 func_800525C0(Obj *, s32);
extern void func_8005242C(Obj *, s32);
extern void func_80052884(Obj *);
extern void func_8013DF60(Obj *);

s32 func_8013E058(Obj *arg0) {
    s32 t;

    if (arg0->unk81 == 0 || arg0->unk80 == 1 || arg0->unk80 == 0xB) {
        return 0;
    }
    if ((arg0->unk50.w >> 28) == 0xB) {
        t = func_800721D0(arg0->unk50.h & 0xFFF);
        func_80051E54(arg0);
        if (func_800525C0(arg0, t) != 0) {
            func_8005242C(arg0, t);
            func_80052884(arg0);
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[4];
            arg0->unk50.w = 0;
            return 1;
        }
        func_8013DF60(arg0);
        arg0->unk50.w = 0;
        return 0;
    }
}
