#include "ctx.h"

typedef struct Struct80051F3C {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0xE3 - 0x30];
    u8 unkE3;
} Struct80051F3C;

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern void *func_800A3820(void *, s32, s32);
extern void func_80051EB8(Struct80051F3C *, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Obj_PlaySE_80055424(Struct80051F3C *, s32);
extern void func_8005218C(Struct80051F3C *);

void func_80051F3C(Struct80051F3C *arg0) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->unk24;
    sp18.vy = arg0->unk28;
    sp18.vz = arg0->unk2C;
    sp10 = sp18;
    func_80051EB8(arg0, 1);
    if ((arg0->unkE3 & 3) == 2) {
        Effect_Spawn_80069918(0x102, &sp10);
        Obj_PlaySE_80055424(arg0, 0x6E);
    } else {
        Effect_Spawn_80069918(0x106, &sp10);
    }
    func_8005218C(arg0);
}
