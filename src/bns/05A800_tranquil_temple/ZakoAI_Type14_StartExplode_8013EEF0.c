#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Sub88 {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub88;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern Player D_800EC2A0_player;
extern u8 D_800B1D08_ringTemplate1[];

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Effect_SpawnGlow_8006EDD8(Vec3u *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3u *, u8 *, s32, s32, s32);

void ZakoAI_Type14_StartExplode_8013EEF0(Zako *z) {
    Vec3u pos;
    u16 frame;

    z->state = 2;
    z->anim = 3;
    frame = ((Sub88 *)z->animTable)->anim3Start;
    z->kbMode = 0;
    z->flags.w &= 0xFFEFFFFF;
    z->flags.w &= ~0x1000;
    z->unk8F = 0;
    z->animFrame = frame;
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
    pos.x = z->posX;
    pos.y = z->posY;
    pos.z = z->posZ;
    Effect_SpawnGlow_8006EDD8(&pos, 0, 0x1B0, 0xC);
    pos.y -= 0x80;
    Effect_SpawnRings_800702E4(&pos, D_800B1D08_ringTemplate1, 1, 0xC, 0);
}
