#include "ctx.h"
#include "zako.h"

typedef struct Sprite {
    u16 x;                              // 0x00 beam point position (AimBeam: midpoint of attach0/attach1)
    u16 y;                              // 0x02
    u16 z;                              // 0x04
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

extern void Effect_DrawTexturedSphere_8006E614(Sprite *, s32, s32, s32);
extern Prim *Zako_AddGrabHitSphere_80058344(Zako *, Sprite *, s16);

void ZakoAI_Type6A_BeamGlow_8013E310(Zako *z, Sprite *sprite, s32 scale, s32 hitRadius) {
    Effect_DrawTexturedSphere_8006E614(sprite, scale, 4, 0x645050);

    if (hitRadius != 0) {
        sprite->y += 0x80;
        z->hit[0] = (s32) Zako_AddGrabHitSphere_80058344(z, sprite, (s16) hitRadius);
        ((Prim *)z->hit[0])->unk18 = -z->dir.vx;
        ((Prim *)z->hit[0])->unk1C = -z->dir.vz;
        sprite->y -= 0x80;
    }
}
