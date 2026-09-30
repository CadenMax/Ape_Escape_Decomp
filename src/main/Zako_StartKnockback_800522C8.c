#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 func_8002FB70(s16);
extern s32 func_8002FC40(s16);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Matrix_FromDirXZ_80014824(void *, MATRIX *);
extern void Obj_TurnToward_8005687C(void *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4);

void Zako_StartKnockback_800522C8(Zako *z, void *dir, s32 speed, s16 arg3) {
    MATRIX mtx;

    switch (z->kbMode) {
    case 4:
        z->velX = 0;
        z->velY = -((func_8002FB70(arg3) * (s16)speed * 2) >> 12);
        z->velZ = -((func_8002FC40(arg3) * (s16)speed * 2) >> 12);
        break;
    case 5:
        z->velZ = -speed;
        z->velY = 0;
        z->velX = 0;
        z->kbSlideDecel = arg3;
        z->kbSlide = speed * 8;
        break;
    }
    Matrix_FromDirXZ_80014824(dir, &mtx);
    func_800300D0(&mtx, (SVECTOR *)&z->velX, (SVECTOR *)&z->velX);
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
    z->hitFlash = 0x14;
    z->kbFrames = 0;
    z->flags.w = z->flags.w & ~0x400;
    z->flags.w = z->flags.w & ~0x20;
    z->flags.w = z->flags.w & ~0x100000;
}
