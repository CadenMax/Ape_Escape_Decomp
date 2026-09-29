#include "ctx.h"

typedef struct Rect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct Actor {
    /* 0x00 */ u8 unk00[0x44];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ u8 unk4C[0x10];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 unk5E[0x21];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81[0x7];
    /* 0x88 */ u16 *unk88;
    /* 0x8C */ u8 unk8C[0x10];
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ u8 unk9E[0x2];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 unkA2[0xE];
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ u8 unkB2[0x2E];
    /* 0xE0 */ u32 unkE0;
} Actor;

extern void func_80055F3C(Actor *, s32);
extern void func_80058154(Actor *, s32);
extern void func_80055E8C(Actor *, s32);
extern void func_8013DE24(Actor *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);

void func_8013DE78(Actor *actor) {
    if (((actor->unkE0 >> 3) & 1) == 0) {
        actor->unkA0 = 0x32;
        actor->unkB0 = 0x5B;
        actor->unk48 = 2;
        actor->unk4A = 0x103;
        actor->unkB0 = 0x16;
        actor->unk44 = 0xDC;
        actor->unk46 = 0xA0;
        func_80055F3C(actor, 0x13);
        actor->unk7F = 0;
        actor->unk5C = *actor->unk88;
        actor->unkE0 |= 8;
    }
    func_80058154(actor, actor->unk44);
    if (actor->unk80 == 1) {
        func_80055E8C(actor, 0x13);
        func_8013DE24(actor, actor->unk9C, 0x1C);
        Obj_ApplyVelocity_80055510(actor);
    }
}
