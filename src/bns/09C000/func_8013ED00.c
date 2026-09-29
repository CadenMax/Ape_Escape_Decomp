#include "ctx.h"

typedef struct SubEntry {
    u16 unk0;
    u16 unk2;
} SubEntry;

typedef struct Actor {
    char unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char unk2E[0x5C - 0x2E];
    u16 unk5C;
    u16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char unk66[0x7F - 0x66];
    u8 unk7F;
    char unk80[0x88 - 0x80];
    SubEntry *unk88;
    char unk8C[0xB4 - 0x8C];
    s32 unkB4;
    char unkB8[0xE0 - 0xB8];
    s32 unkE0;
} Actor;

extern void Obj_PlaySE_80055424(Actor *, s32);
extern s32 func_8005830C(Actor *, s32);
extern s32 func_8005815C(s32, s32, s16, s16, s32, s32, s32);

void func_8013ED00(Actor *arg0, s32 arg1) {
    s32 temp;

    temp = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    if (temp == 0x2A) {
        Obj_PlaySE_80055424(arg0, 0x1A);
    }
    if (!(arg0->unkE0 & 1) && (temp >= 0x30) && (temp < 0x36)) {
        if (func_8005830C(arg0, 0) == 6) {
            arg0->unkE0 |= 1;
            return;
        }
        arg0->unkB4 = func_8005815C(arg1, 0x12C,
            (s16) (arg0->unk24 + ((arg0->unk60 * 25) >> 9)),
            (s16) (arg0->unk28 - 0xC8),
            (s16) (arg0->unk2C + ((arg0->unk64 * 25) >> 9)), 1, 0x203);
    }
}
