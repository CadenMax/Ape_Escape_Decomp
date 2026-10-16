#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Sub88 {
    u8 pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub88;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Player D_800EC2A0_player;
extern u8 D_800B1D08_ringTemplate1;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Effect_SpawnGlow_8006EDD8(Vec3s *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);

void ZakoAI_Type14_StartExplode_8013F644(Zako *self) {
    Vec3s pos;

    self->state = 2;
    self->anim = 3;
    self->animFrame = ((Sub88 *)self->animTable)->anim3Start;
    self->kbMode = 0;
    self->flags.w &= 0xFFEFFFFF;
    self->flags.w &= ~0x1000;
    self->unk8F = 0;
    Obj_TurnToward_8005687C(self, (s16)(D_800EC2A0_player.posX - self->posX), (s16)(D_800EC2A0_player.posZ - self->posZ), 0, 0x1000);
    pos.x = self->posX;
    pos.y = self->posY;
    pos.z = self->posZ;
    Effect_SpawnGlow_8006EDD8(&pos, 0, 0x1B0, 0xC);
    pos.y -= 0x80;
    Effect_SpawnRings_800702E4(&pos, &D_800B1D08_ringTemplate1, 1, 0xC, 0);
}
