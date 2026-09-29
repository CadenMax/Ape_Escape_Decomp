#include "ctx.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
} Unk88Entry;

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x28 - 0x26];
    u16 unk28;
    char pad2A[0x2C - 0x2A];
    u16 unk2C;
    char pad2E[0x5C - 0x2E];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    Unk88Entry *unk88;
    char pad8C[0xE0 - 0x8C];
    s32 unkE0;
} Actor;

extern void func_8005698C(Actor *);
extern void func_80058240(Actor *, s32, s32, s32, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Sound_PlaySE_800878D0(s32);

void func_8013E6F4(Actor *arg0) {
    s16 sp20[3];

    if (arg0->unk5C < arg0->unk88[arg0->unk7F].unk0 + 0x3F) {
        func_8005698C(arg0);
        return;
    }
    if (arg0->unk5C < arg0->unk88[arg0->unk7F].unk2 - 0x14) {
        arg0->unkE0 &= ~1;
        sp20[0] = arg0->unk24;
        sp20[1] = arg0->unk28;
        sp20[2] = arg0->unk2C;
        func_80058240(arg0, 0x258, sp20[0], sp20[1], sp20[2], 1, 0x203);
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk2 - 0x16) {
            sp20[1] += 0x50;
            Effect_Spawn_80069918(0x117, sp20);
            Sound_PlaySE_800878D0(0x67);
        }
    }
}
