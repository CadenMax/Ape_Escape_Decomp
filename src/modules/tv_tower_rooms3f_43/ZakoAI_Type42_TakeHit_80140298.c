#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Vec3u;

extern Player D_800EC2A0_player;

extern s32 ZakoAI_Type42_CheckValidHit_8014018C(void);
extern void *memset(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, Vec3u *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

s32 ZakoAI_Type42_TakeHit_80140298(Zako *self) {
    Vec3u sp18;
    Vec3u pos;
    s32 life;
    s32 left;

    // CheckValidHit takes the zako; self reaches it through a0
    if ((self->state != 5) && (self->state != 2) && (ZakoAI_Type42_CheckValidHit_8014018C() != 0)) {
        memset(&pos, 0, 8);
        pos.x = self->posX;
        pos.y = self->posY;
        pos.z = self->posZ;
        sp18 = pos;
        Effect_Spawn_80069918(5, &sp18);
        Effect_Spawn_80069918(0x108, &sp18);
        life = self->life;
        self->status = 0;

        if (life != 0) {
            left = life - 1;
            self->life = left;

            if (((left & 0xFF) != 0) && ((self->flags.w & 1) != 0)) {
                self->state = 5;
                self->anim = 4;
                self->animFrame = self->animTable[8];
                Obj_PlaySE_80055424(self, 0x78);
            } else {
                self->life = 0;
                Zako_SpawnEffect_80057524(self, 0x102, 0, 0x12C, 0);
                Obj_PlaySE_80055424(self, 0x79);
                self->status = 2;
                self->velY = -0x5A;
                self->state = 6;
                self->rotZ = 0;
                self->rotX = 0;
                self->flags.w &= ~1;
                self->anim = 1;
                self->flags.w = (self->flags.w & 0xFF3FFFFF) | 0x400000;
                self->animFrame = self->animTable[2];
                Zako_SetTypeModel_80052058(self, 0x8D);
            }

            Obj_TurnToward_8005687C(self, D_800EC2A0_player.posX - self->posX, D_800EC2A0_player.posZ - self->posZ, 0, 0x1000);
            return 1;
        }

        Obj_PlaySE_80055424(self, 0x60);
        return 1;
    }

    return 0;
}
