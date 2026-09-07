#include "ctx.h"

typedef struct Sprite {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 padC[0x78 - 0xC];
} Sprite;

typedef struct Prim {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0x1C - 0x1A];
    s16 unk1C;
} Prim;

typedef struct Actor {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x64 - 0x62];
    u16 unk64;
    u8 pad66[0xB4 - 0x66];
    Prim *unkB4;
} Actor;

extern void func_8006E614(Sprite *, s32, s32, s32);
extern Prim *func_80058344(Actor *, Sprite *, s16);

void func_8013E310(Actor *actor, Sprite *sprite, s32 arg2, s32 arg3) {
    func_8006E614(sprite, arg2, 4, 0x645050);
    if (arg3 != 0) {
        sprite->unk2 += 0x80;
        actor->unkB4 = func_80058344(actor, sprite, (s16) arg3);
        actor->unkB4->unk18 = -actor->unk60;
        actor->unkB4->unk1C = -actor->unk64;
        sprite->unk2 -= 0x80;
    }
}
