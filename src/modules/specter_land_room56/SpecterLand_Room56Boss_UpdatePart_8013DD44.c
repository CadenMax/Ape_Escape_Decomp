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
extern u16 D_80144BFA_frameCount;
extern UnkMtx D_800F48B0_poseMat6[];
extern UnkMtx D_800F4810_poseMat1;
extern u8 D_80143D00_partScale[];
extern Room56BossPart D_801444F8_bossParts1[];

extern s32 SpecterLand_Room56Boss_DrawPart_8013D1FC(Room56BossPart *, u8 *, s32);
extern void ApplyMatrixSV(UnkMtx *, u8 *, SVECTOR *);

void SpecterLand_Room56Boss_UpdatePart_8013DD44(Room56BossPart *self) {
    s32 color;
    s32 x;
    UnkMtx *m;
    u8 *base;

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
            color = (((x * 12) + 1) << 16) | ((x * 3) << 10) | (x << 4);
            break;
        case 1:
            color = (x << 20) | ((x * 3) << 10) | ((x * 8) + 1);
            break;
        }
    } else if (self->hp == 2 && self->maxHp != 2) {
        x = D_80144BE8_bossCtl.frameCount & 0xF;
        if (x >= 8) {
            x = 0xF - x;
        }

        color = (x << 4) | 0x10000;
    } else if (self->hp < 2) {
        x = D_80144BFA_frameCount & 7;
        if (x >= 4) {
            x = 7 - x;
        }

        color = (x << 5) | 0x10000;
    }

    if (SpecterLand_Room56Boss_DrawPart_8013D1FC(self, D_80143D00_partScale, color) != 0) {
        return;
    }

    if (self == &D_801444F8_bossParts1[0] || self == &D_801444F8_bossParts1[1] || self == &D_801444F8_bossParts1[4] || self == &D_801444F8_bossParts1[5]) {
        ApplyMatrixSV(&D_800F4810_poseMat1, self->verts + 0x50, &self->base);
        self->base.vx += D_800F4810_poseMat1.tx;
        self->base.vy += D_800F4810_poseMat1.ty;
        self->base.vz += D_800F4810_poseMat1.tz;
        self->tip = self->base;
    } else if (self == &D_801444F8_bossParts1[2] || self == &D_801444F8_bossParts1[3]) {
        m = D_800F48B0_poseMat6;
        base = self->verts;
        ApplyMatrixSV(m, base + 0x340, &self->base);
        self->base.vx += m->tx;
        self->base.vy += m->ty;
        self->base.vz += m->tz;
        m += 3;
        ApplyMatrixSV(m, base + 0x480, &self->tip);
        self->tip.vx += m->tx;
        self->tip.vy += m->ty;
        self->tip.vz += m->tz;
    }
}
