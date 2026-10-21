#include "ctx.h"
#include "room56boss.h"

typedef struct UnkMtx {
    u8 pad0[0x14]; // 0x00
    u16 tx; // 0x14
    u16 txh; // 0x16
    u16 ty; // 0x18
    u16 tyh; // 0x1A
    u16 tz; // 0x1C
    u16 tzh; // 0x1E
} UnkMtx;

extern Room56BossCtl D_80144BE8_bossCtl;
extern UnkMtx D_800F48B0_poseMat6;
extern u8 D_80144394_phase2BodyScale[];

extern s32 SpecterLand_Room56Boss_DrawPart_8013D1FC(Room56BossPart *, u8 *, s32);
extern void ApplyMatrixSV(UnkMtx *, u8 *, SVECTOR *);

void SpecterLand_Room56Boss_DrawPhase2Body_801420BC(Room56BossPart *self) {
    s32 color;
    s32 x;

    if (D_80144BE8_bossCtl.phase2BodyGone != 0) {
        return;
    }

    if (D_80144BE8_bossCtl.recoil != 0) {
        if (D_80144BE8_bossCtl.recoilAxis == 0) {
            self->posZ -= D_80144BE8_bossCtl.recoil;
        } else {
            self->posY -= D_80144BE8_bossCtl.recoil;
        }

        D_80144BE8_bossCtl.recoil += D_80144BE8_bossCtl.recoilVel;
        D_80144BE8_bossCtl.recoilVel += 8;

        if (D_80144BE8_bossCtl.recoil > 0) {
            D_80144BE8_bossCtl.recoil = 0;
        }
    }

    color = 0;

    if (D_80144BE8_bossCtl.flashTimer != 0) {
        x = D_80144BE8_bossCtl.frameCount & 0xF;
        if (x >= 8) {
            x = 0xF - x;
        }

        switch (D_80144BE8_bossCtl.flashKind) {
        case 0:
            color = 0x808000 | ((x * 8) + 0x80);
            break;
        case 1:
            color = (((x * 8) + 0x80) << 16) | ((x + 0x80) << 8) | 0x80;
            break;
        }
    } else if (self->hp == 2) {
        x = D_80144BE8_bossCtl.frameCount & 0xF;
        if (x >= 8) {
            x = 0xF - x;
        }

        color = (x << 4) | 0x10000;
    } else if (self->hp < 2) {
        x = D_80144BE8_bossCtl.frameCount & 7;
        if (x >= 4) {
            x = 7 - x;
        }

        color = (x << 5) | 0x10000;
    }

    if (SpecterLand_Room56Boss_DrawPart_8013D1FC(self, D_80144394_phase2BodyScale, color) != 0) {
        return;
    }

    ApplyMatrixSV(&D_800F48B0_poseMat6, self->verts + 0x800, &self->base);
    self->base.vx += D_800F48B0_poseMat6.tx;
    self->base.vy += D_800F48B0_poseMat6.ty;
    self->base.vz += D_800F48B0_poseMat6.tz;
    ApplyMatrixSV(&D_800F48B0_poseMat6, self->verts + 0x750, &self->tip);
    self->tip.vx += D_800F48B0_poseMat6.tx;
    self->tip.vy += D_800F48B0_poseMat6.ty;
    self->tip.vz += D_800F48B0_poseMat6.tz;
}
