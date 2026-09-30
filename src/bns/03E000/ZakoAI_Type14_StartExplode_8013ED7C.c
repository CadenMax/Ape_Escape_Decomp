#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    char pad0[0xC];
    u16 unkC;
} SubA;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern Player D_800EC2A0_player;

extern u8 D_800B1D08[];

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Effect_SpawnGlow_8006EDD8(Vec3u *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3u *, u8 *, s32, s32, s32);

void ZakoAI_Type14_StartExplode_8013ED7C(Zako *arg0) {
    Vec3u sp18;
    u32 temp;

    arg0->state = 2;
    arg0->anim = 3;
    arg0->animFrame = ((SubA *)arg0->animTable)->unkC;
    arg0->kbMode = 0;
    temp = arg0->flags.w & 0xFFEFFFFF;
    arg0->flags.w = temp & 0xFFFFEFFF;
    arg0->unk8F = 0;
    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->posX), (s16) (D_800EC2A0_player.posZ - arg0->posZ), 0, 0x1000);
    sp18.x = arg0->posX;
    sp18.y = arg0->posY;
    sp18.z = arg0->posZ;
    Effect_SpawnGlow_8006EDD8(&sp18, 0, 0x1B0, 0xC);
    sp18.y -= 0x80;
    Effect_SpawnRings_800702E4(&sp18, D_800B1D08, 1, 0xC, 0);
}
