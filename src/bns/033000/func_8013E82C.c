#include "ctx.h"

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x54];
    u8 unk80;
    u8 pad81[0xE];
    u8 unk8F;
    u8 pad90[4];
    u16 unk94;
    s16 unk96;
    u16 unk98;
} Actor;

extern s32 func_80056C78(Actor *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern void Obj_Countdown_800558AC(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);

void func_8013E82C(Actor *arg0) {
    s16 height;

    height = func_80056C78(arg0, 0, 0, 0);
    arg0->unk96 += 7;
    Obj_ApplyVelocity_80055510(arg0);
    if (height < arg0->unk28) {
        arg0->unk28 = height;
        if (arg0->unk8F == 2) {
            arg0->unk80 = 2;
            arg0->unk96 = 0;
            Obj_Countdown_800558AC(arg0, 0x28);
        } else {
            arg0->unk96 = -arg0->unk96 / 3;
            arg0->unk8F++;
            arg0->unk94 = (s16)arg0->unk94 / 2;
            arg0->unk98 = (s16)arg0->unk98 / 2;
            Obj_PlaySE_80055424(arg0, 0x51);
        }
    }
}
