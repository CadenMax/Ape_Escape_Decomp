#include "ctx.h"
#include "zako.h"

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

extern void func_8006E614(Sprite *, s32, s32, s32);
extern Prim *Zako_AddGrabHitSphere_80058344(Zako *, Sprite *, s16);

void ZakoAI_Type6A_BeamGlow_8013E310(Zako *actor, Sprite *sprite, s32 arg2, s32 arg3) {
    func_8006E614(sprite, arg2, 4, 0x645050);
    if (arg3 != 0) {
        sprite->unk2 += 0x80;
        actor->hit[0] = (s32) Zako_AddGrabHitSphere_80058344(actor, sprite, (s16) arg3);
        ((Prim *)actor->hit[0])->unk18 = -actor->dir.vx;
        ((Prim *)actor->hit[0])->unk1C = -actor->dir.vz;
        sprite->unk2 -= 0x80;
    }
}
