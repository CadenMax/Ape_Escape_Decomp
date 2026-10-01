#include "ctx.h"
#include "boxer.h"

extern Boxer D_80146380_boxers[];
extern u8 D_8014B7A0_boxerModelBufs[];
extern u8 D_80159FA0_boxerModelCopies[];
extern u8 D_801613A0_boxer2ModelCopy[];
extern u8 *D_800BCE80_anims;
extern s16 D_800BCE2A_downCount;
extern s16 D_800BCE28_downTimer;
extern u16 D_800BCE04_gameFlags;
extern u16 D_800BCE08_menuPadPort;
extern void Boxing_InitBoxerPrims_80104FF0(Boxer *, s32);
extern void Boxing_ResetBoxerState_80104DC8(Boxer *, s32);
extern void Boxing_InitCpuParams_8011311C(Boxer *, s32);

void Boxing_InitBoxers_801053FC(void) {
    Boxer *p = D_80146380_boxers;
    Boxer *q;
    Boxer *r;
    u8 *d;
    u16 v;

    p[0].z = -0x80;
    p[0].slot = 0;
    p[0].x = 0;
    p[0].y = 0;
    p[0].facing = 0;
    p[1].slot = 1;
    p[1].x = 0;
    p[1].y = 0;
    if (p[1].id >= 0x14) {
        p[1].z = 0x78;
    } else {
        p[1].z = 0x80;
    }
    q = D_80146380_boxers;
    q[1].facing = 0x800;
    d = D_8014B7A0_boxerModelBufs;
    q[0].skeleton = d + ((s32 *)d)[1];
    q[0].model[0] = d + ((s32 *)d)[0];
    d = D_80159FA0_boxerModelCopies;
    q[0].model[1] = d + ((s32 *)d)[0];
    d -= 0x7400;
    q[1].skeleton = d + ((s32 *)d)[1];
    q[1].model[0] = d + ((s32 *)d)[0];
    d = D_801613A0_boxer2ModelCopy;
    q[1].model[1] = d + ((s32 *)d)[0];
    Boxing_InitBoxerPrims_80104FF0(&q[0], 0);
    Boxing_ResetBoxerState_80104DC8(&q[0], 0);
    q[0].downTimer = 0;
    q[0].anim = D_800BCE80_anims + *(s32 *)D_800BCE80_anims;
    q[0].animFrame = 0;
    q[0].altHeadIndex = 0;
    Boxing_InitCpuParams_8011311C(&q[0], 0);
    r = &q[1];
    Boxing_InitBoxerPrims_80104FF0(r, 1);
    Boxing_ResetBoxerState_80104DC8(r, 0);
    r->downTimer = 0;
    r->anim = D_800BCE80_anims + *(s32 *)D_800BCE80_anims;
    r->animFrame = 0;
    r->altHeadIndex = 0;
    Boxing_InitCpuParams_8011311C(r, 0);
    D_800BCE28_downTimer = D_800BCE2A_downCount = 0;
    if (!(D_800BCE04_gameFlags & 0x1000)) {
        v = D_800BCE08_menuPadPort;
        q[0].padPort = v;
        v ^= 1;
    } else {
        v = 1;
        q[0].padPort = 0;
    }
    q[1].padPort = v;
}
