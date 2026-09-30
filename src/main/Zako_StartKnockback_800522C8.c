#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 func_8002FB70(s16);
extern s32 func_8002FC40(s16);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Matrix_FromDirXZ_80014824(void *, MATRIX *);
extern void Obj_TurnToward_8005687C(void *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4);

void Zako_StartKnockback_800522C8(Zako *arg0, void *arg1, s32 arg2, s16 arg3) {
    MATRIX sp18;

    switch (arg0->kbMode) {
    case 4:
        arg0->velX = 0;
        arg0->velY = -((func_8002FB70(arg3) * (s16)arg2 * 2) >> 12);
        arg0->velZ = -((func_8002FC40(arg3) * (s16)arg2 * 2) >> 12);
        break;
    case 5:
        arg0->velZ = -arg2;
        arg0->velY = 0;
        arg0->velX = 0;
        arg0->kbSlideDecel = arg3;
        arg0->kbSlide = arg2 * 8;
        break;
    }
    Matrix_FromDirXZ_80014824(arg1, &sp18);
    func_800300D0(&sp18, (SVECTOR *)&arg0->velX, (SVECTOR *)&arg0->velX);
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0x1000);
    arg0->hitFlash = 0x14;
    arg0->kbFrames = 0;
    arg0->flags.w = arg0->flags.w & ~0x400;
    arg0->flags.w = arg0->flags.w & ~0x20;
    arg0->flags.w = arg0->flags.w & ~0x100000;
}
