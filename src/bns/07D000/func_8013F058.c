#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    s16 unk24;
    s16 pad26;
    s16 unk28;
    s16 pad2A;
    s16 unk2C;
    char pad2E[0xAC - 0x2E];
    s16 unkAC;
} Actor;

extern u16 D_800AE9D0;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, s16 *);

void func_8013F058(Actor *actor, s32 arg1) {
    s16 sp[3];
    s32 angle;
    u16 r;

    if (arg1 != 0) {
        r = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = r;
        angle = (actor->unkAC + (((s32) (r >> 8) << 12) / 1020) + 0x600) % 0x1000;
    } else {
        r = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = r;
        angle = (actor->unkAC + (((s32) (r >> 8) << 12) / 510) + 0xC00) % 0x1000;
    }

    sp[0] = actor->unk24 + ((func_8002FC40(angle) * 256) >> 12);
    r = *(u16 *) ((u8 *) &D_800AE9D0 + 2) * 5 + 1;
    *(u16 *) ((u8 *) &D_800AE9D0 + 2) = r;
    sp[1] = actor->unk28 - (r >> 8) - 0xC8;
    sp[2] = actor->unk2C + ((func_8002FB70(angle) * 256) >> 12);
    Effect_Spawn_80069918(7, sp);
}
