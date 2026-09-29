#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x7F - 0x2E];
    u8 unk7F;
    char pad80[0x8F - 0x80];
    u8 unk8F;
    char pad90[0xB4 - 0x90];
    s32 unkB4;
    char padB8[0xC9 - 0xB8];
    u8 unkC9;
} Actor;

extern void func_80051DEC(void);
extern s32 func_8005830C(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80051E54(Actor *);
extern s32 func_80058240(Actor *, s32, s32, s32, s32, s32, s32);

void func_8013F37C(Actor *arg0) {
    if (arg0->unk8F != 0) {
        arg0->unk8F--;
        if (arg0->unk8F == 0) {
            func_80051DEC();
        }
        return;
    }
    if (func_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x1C);
        arg0->unk8F = 0x1E;
        func_80051E54(arg0);
        arg0->unkC9 = 0;
        return;
    }
    if (arg0->unk7F == 1) {
        arg0->unkB4 = func_80058240(arg0, 0xC8, arg0->unk24, (s16)(arg0->unk28 - 0xA0), arg0->unk2C, 0xA01, 0x101);
    }
}
