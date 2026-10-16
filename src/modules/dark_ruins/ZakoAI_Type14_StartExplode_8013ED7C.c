#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} SubA;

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

void ZakoAI_Type14_StartExplode_8013ED7C(Zako *self) {
    Vec3u pos;
    u32 temp;

    self->state = 2;
    self->anim = 3;
    self->animFrame = ((SubA *)self->animTable)->anim3Start;
    self->kbMode = 0;
    temp = self->flags.w & 0xFFEFFFFF;
    self->flags.w = temp & 0xFFFFEFFF;
    self->unk8F = 0;
    Obj_TurnToward_8005687C(self, (s16) (D_800EC2A0_player.posX - self->posX), (s16) (D_800EC2A0_player.posZ - self->posZ), 0, 0x1000);
    pos.x = self->posX;
    pos.y = self->posY;
    pos.z = self->posZ;
    Effect_SpawnGlow_8006EDD8(&pos, 0, 0x1B0, 0xC);
    pos.y -= 0x80;
    Effect_SpawnRings_800702E4(&pos, D_800B1D08_ringTemplate1, 1, 0xC, 0);
}
