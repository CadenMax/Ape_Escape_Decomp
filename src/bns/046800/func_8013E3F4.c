#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char unk2E[0x48 - 0x2E];
    s16 unk48;
    s16 unk4A;
    char unk4C[0x50 - 0x4C];
    u32 unk50;
    char unk54[0x80 - 0x54];
    u8 unk80;
    char unk81[0xB4 - 0x81];
    s32 unkB4;
    char unkB8[0xE0 - 0xB8];
    u8 unkE0;
} Actor;

extern s32 func_8005830C(Actor *, s32);
extern void func_8013E3A0(Actor *);
extern s32 func_80058240(Actor *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8005746C(Actor *, s32, s32, s32);
extern void func_80052600(Actor *);
extern void func_80052884(Actor *);

void func_8013E3F4(Actor *arg0) {
    s32 v1;

    if (arg0->unk80 == 6) {
        return;
    }
    if (func_8005830C(arg0, 0) == 6) {
        func_8013E3A0(arg0);
    }
    v1 = arg0->unk80;
    if (v1 != 0) {
        if (v1 >= 3) {
            if (v1 >= 6) {
                goto block_8;
            }
            goto block_9;
        }
        arg0->unkB4 = func_80058240(arg0, 100, arg0->unk24, arg0->unk28, arg0->unk2C, arg0->unk48, arg0->unk4A);
    }
block_8:
    if ((arg0->unk50 >> 28) == 0xB) {
        Obj_PlaySE_80055424(arg0, 0x67);
        func_8005746C(arg0, 0, 0, 0);
        func_8013E3A0(arg0);
    }
    return;
block_9:
    if ((arg0->unk50 >> 28) == 0xB) {
        if ((arg0->unkE0 >> 7) == 0) {
            func_80052600(arg0);
            func_80052884(arg0);
        }
    }
}
