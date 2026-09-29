#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    s16 unk24;      /* 0x24 */
    char pad26[2];
    u16 unk28;      /* 0x28 */
    char pad2A[2];
    s16 unk2C;      /* 0x2C */
    char pad2E[0x16];
    u16 unk44;      /* 0x44 */
    char pad46[0x1A];
    s16 unk60;      /* 0x60 */
    s16 unk62;
    s16 unk64;
    char pad66[0x2E];
    u16 unk94;      /* 0x94 */
    u16 unk96;
    u16 unk98;
    char pad9A[0xE];
    u16 unkA8;      /* 0xA8 */
    char padAA[0xA];
    s32 unkB4;      /* 0xB4 */
    char padB8[4];
    s16 unkBC;      /* 0xBC */
    s16 unkBE;
    s16 unkC0;
    char padC2[0x1E];
    s32 unkE0;      /* 0xE0 */
} Actor;

extern s32 func_8005830C(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80056DE4(Actor *, s32, s32, s32);
extern s32 func_80055738(Actor *, s32, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s32 func_80058240(Actor *, s32, s32, s32, s32, s32, s32);
extern void func_8013F0A0(Actor *);

void func_8013F260(Actor *actor) {
    s16 *ptr;

    if (func_8005830C(actor, 0) == 6) {
        Obj_PlaySE_80055424(actor, 0x5F);
        func_8013F0A0(actor);
        return;
    }
    if (*(u16 *)((u8 *)&actor->unkE0 + 2) & 1) {
        func_80056DE4(actor, 0x53, 0x37, 0);
    }
    if (func_80055738(actor, actor->unkBC, actor->unkBE, actor->unkC0, (s32)((s16)actor->unkA8) >> 3) != 0) {
        func_8013F0A0(actor);
        return;
    }
    ptr = &actor->unk60;
    actor->unk60 = actor->unk94;
    ptr[1] = actor->unk96;
    ptr[2] = actor->unk98;
    actor->unkE0 = (actor->unkE0 & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(actor);
    actor->unkB4 = func_80058240(actor, (s16)(actor->unk44 + 0x32), actor->unk24, (s16)(actor->unk28 - 0x1E), actor->unk2C, 1, 0x103);
}
