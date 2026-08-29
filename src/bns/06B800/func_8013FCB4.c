#include "ctx.h"

typedef struct Actor {
    char pad0[0x80];
    /* 0x80 */ s8 unk80;
    char pad81[0x15];
    /* 0x96 */ s16 unk96;
    char pad98[0x1C];
    /* 0xB4 */ s32 unkB4;
} Actor;

extern void func_80052058(Actor *, s32);
extern void func_80072078(s32);
extern void func_8007CE24(void *);
extern u8 D_801438A8;

void func_8013FCB4(Actor *arg0) {
    func_80052058(arg0, 0x82);
    func_80072078(arg0->unkB4);
    func_8007CE24(&D_801438A8);
    arg0->unk80 = 6;
    arg0->unk96 = 0;
}
