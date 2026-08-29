#include "ctx.h"

typedef struct SubEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SubEntry;

typedef struct Actor {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x8E - 0x2C];
    u8 unk8E;
    u8 unk8F;
    SubEntry *unk90;
    s16 unk94;
    s16 unk96;
} Actor;

extern void func_8013D968(s32 *, s32, s32);
extern s32 func_80055AC0(Actor *, s32, s32, s32);

s32 func_8013DBAC(Actor *arg0, s16 arg1) {
    s32 sp10;
    SubEntry *temp_s0;

    temp_s0 = arg0->unk90 + arg0->unk8E;
    sp10 = temp_s0->unk2 - arg0->unk28;
    func_8013D968(&sp10, 0xA, -0xA);
    arg0->unk96 = (s16) sp10;
    return func_80055AC0(arg0, temp_s0->unk0, temp_s0->unk4, arg1) != 0;
}
