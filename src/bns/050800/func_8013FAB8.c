#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x8C];
    s16 unkBC;
    char unkBE[0x2];
    s16 unkC0;
    char unkC2[0x12];
    s16 unkD4;
    s16 unkD6;
} Actor;

extern s32 func_8013FA40(s32);
extern void func_8013FA60(s16 *, s32);

void func_8013FAB8(Actor *actor) {
    actor->unkD4 += func_8013FA40(actor->unk24 - actor->unkBC) * 10;
    actor->unkD6 += func_8013FA40(actor->unk2C - actor->unkC0) * 10;
    func_8013FA60(&actor->unkD4, 0x17C);
    func_8013FA60(&actor->unkD6, 0x17C);
    actor->unkBC = actor->unk24;
    actor->unkC0 = actor->unk2C;
}
