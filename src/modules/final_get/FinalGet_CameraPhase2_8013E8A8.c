#include "ctx.h"
#include "finalget.h"
#include "player.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
    s16 tx;
    s16 ty;
    s16 tz;
} Scratch;

extern FinalGetBoss D_80142338_boss;
extern Player D_800EC2A0_player;
extern FinalGetCtl D_80142320_bossCtl;
extern void FinalGet_CaptureSequence_8013EA9C(s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);

#define SCR ((Scratch *)0x1F800000)

s32 FinalGet_CameraPhase2_8013E8A8(s32 cam) {
    s32 a = cam;
    Scratch *sp = (Scratch *)0x1F800000;
    FinalGetBoss *obj = &D_80142338_boss;
    FinalGetCtl *st = &D_80142320_bossCtl;
    SVECTOR dir;
    s32 x;
    s32 z;

    if (st->capture != 0) {
        FinalGet_CaptureSequence_8013EA9C(cam);
        return 1;
    }

    dir.vx = obj->posX - D_800EC2A0_player.posX;
    dir.vy = obj->posY - D_800EC2A0_player.posY;
    dir.vz = obj->posZ - D_800EC2A0_player.posZ;
    VectorNormalSS(&dir, &dir);
    x = dir.vx;
    z = dir.vz;
    sp->x = D_800EC2A0_player.posX - ((x * 381) >> 10);
    sp->y = D_800EC2A0_player.posY - 0x52C;
    sp->z = D_800EC2A0_player.posZ - ((z * 381) >> 10);
    sp->tx = obj->posX;
    sp->ty = obj->posY;
    sp->tz = obj->posZ;

    if ((u8)(st->state - 0x16) < 5) {
        sp->x = x;
        sp->x = D_800EC2A0_player.posX - (sp->x >> 3);
        sp->y = D_800EC2A0_player.posY - 0x12C;
        sp->z = z;
        sp->z = D_800EC2A0_player.posZ - (sp->z >> 3);
    }

    Camera_EaseAt_80047578(a, 0xC, 0x10, 0xC);
    Camera_EaseEye_80047484(a, 0xC, 0x10, 0xC);
    return 1;
}
