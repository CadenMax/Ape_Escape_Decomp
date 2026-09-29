#include "ctx.h"

typedef struct {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Struct8005746C;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void func_8005740C(Vec8 *arg0);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8005746C(Struct8005746C *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->unk24 + arg1;
    sp18.vy = arg0->unk28 - arg2;
    sp18.vz = arg0->unk2C + arg3;
    sp10 = sp18;
    func_8005740C(&sp10);
    Effect_Spawn_80069918(0x117, &sp10);
}
