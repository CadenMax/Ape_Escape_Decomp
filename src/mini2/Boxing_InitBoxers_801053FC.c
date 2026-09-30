#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x31E];
    s16 unk328;
    u8 pad32A[0x76];
    s16 unk3A0;
    s16 unk3A2;
    u8 *unk3A4;
    u8 *unk3A8;
    u8 *unk3AC;
    u8 *unk3B0;
    s16 unk3B4;
    u8 pad3B6[6];
    s16 unk3BC;
    u8 pad3BE[0x3C8];
    u16 unk786;
    u8 pad788[0xA0];
} Player;

extern Player D_80146380_boxers[];
extern u8 D_8014B7A0_boxerModelBufs[];
extern u8 D_80159FA0_boxerModelCopies[];
extern u8 D_801613A0_boxer2ModelCopy[];
extern u8 *D_800BCE80_anims;
extern s16 D_800BCE2A_downCount;
extern s16 D_800BCE28_downTimer;
extern u16 D_800BCE04_gameFlags;
extern u16 D_800BCE08_menuPadPort;
extern void Boxing_InitBoxerPrims_80104FF0(Player *, s32);
extern void Boxing_ResetBoxerState_80104DC8(Player *, s32);
extern void Boxing_InitCpuParams_8011311C(Player *, s32);

void Boxing_InitBoxers_801053FC(void) {
    Player *p = D_80146380_boxers;
    Player *q;
    Player *r;
    u8 *d;
    u16 v;

    p[0].unk6 = -0x80;
    p[0].unk3A0 = 0;
    p[0].unk2 = 0;
    p[0].unk4 = 0;
    p[0].unk8 = 0;
    p[1].unk3A0 = 1;
    p[1].unk2 = 0;
    p[1].unk4 = 0;
    if (p[1].unk3A2 >= 0x14) {
        p[1].unk6 = 0x78;
    } else {
        p[1].unk6 = 0x80;
    }
    q = D_80146380_boxers;
    q[1].unk8 = 0x800;
    d = D_8014B7A0_boxerModelBufs;
    q[0].unk3AC = d + ((s32 *)d)[1];
    q[0].unk3A4 = d + ((s32 *)d)[0];
    d = D_80159FA0_boxerModelCopies;
    q[0].unk3A8 = d + ((s32 *)d)[0];
    d -= 0x7400;
    q[1].unk3AC = d + ((s32 *)d)[1];
    q[1].unk3A4 = d + ((s32 *)d)[0];
    d = D_801613A0_boxer2ModelCopy;
    q[1].unk3A8 = d + ((s32 *)d)[0];
    Boxing_InitBoxerPrims_80104FF0(&q[0], 0);
    Boxing_ResetBoxerState_80104DC8(&q[0], 0);
    q[0].unk328 = 0;
    q[0].unk3B0 = D_800BCE80_anims + *(s32 *)D_800BCE80_anims;
    q[0].unk3B4 = 0;
    q[0].unk3BC = 0;
    Boxing_InitCpuParams_8011311C(&q[0], 0);
    r = &q[1];
    Boxing_InitBoxerPrims_80104FF0(r, 1);
    Boxing_ResetBoxerState_80104DC8(r, 0);
    r->unk328 = 0;
    r->unk3B0 = D_800BCE80_anims + *(s32 *)D_800BCE80_anims;
    r->unk3B4 = 0;
    r->unk3BC = 0;
    Boxing_InitCpuParams_8011311C(r, 0);
    D_800BCE28_downTimer = D_800BCE2A_downCount = 0;
    if (!(D_800BCE04_gameFlags & 0x1000)) {
        v = D_800BCE08_menuPadPort;
        q[0].unk786 = v;
        v ^= 1;
    } else {
        v = 1;
        q[0].unk786 = 0;
    }
    q[1].unk786 = v;
}
