#include "ctx.h"
#include "finalget.h"

extern FinalGetCtl D_80142320_bossCtl;
extern s32 D_80141D00_glowPhase;

extern s32 func_8002FB70(s16);
extern void FinalGet_BossDraw_8013DB94(FinalGetBoss *, s32 *, s32);

void FinalGet_BossDrawScaled_8013DDC4(FinalGetBoss *self) {
    s32 scale[3];
    s32 savedY;
    s32 phase;
    s32 w;
    s16 ang;
    s32 color;

    savedY = self->posY;
    if (D_80142320_bossCtl.state < 0x14) {
        scale[0] = 0x1CCC;
        scale[1] = 0x1CCC;
        scale[2] = 0x1CCC;
        if (D_80142320_bossCtl.state == 0x13) {
            scale[0] = 0x1800;
            scale[1] = 0x1800;
            scale[2] = 0x1800;
        } else if (D_80142320_bossCtl.state == 2) {
            scale[0] = 0x2000 - (D_80142320_bossCtl.timer << 8);
            scale[1] = 0x2000 + (D_80142320_bossCtl.timer << 8);
            scale[2] = 0x2000 - (D_80142320_bossCtl.timer << 8);
        } else if (D_80142320_bossCtl.state == 4) {
            w = (D_80142320_bossCtl.timer << 8) + 0x400;
            scale[0] = w;
            scale[1] = 0x8000 - (D_80142320_bossCtl.timer << 10);
            scale[2] = w;
        } else if (D_80142320_bossCtl.state == 3) {
            if (D_80142320_bossCtl.timer >= 8) {
                return;
            }
            scale[0] = 0x2000 - (D_80142320_bossCtl.timer << 10);
            scale[2] = 0x2000 - (D_80142320_bossCtl.timer << 10);
            scale[1] = 0x2000 + (D_80142320_bossCtl.timer << 12);
        }
        ang = (self->bob + 0x44) % 0x1000;
        self->bob = ang;
        self->posY += func_8002FB70(ang) >> 6;
    } else {
        scale[0] = 0x1000;
        scale[1] = 0x1000;
        scale[2] = 0x1000;
    }

    color = 0;
    if (self->hp == 2) {
        phase = D_80141D00_glowPhase & 0xF;
        if (phase >= 8) {
            phase = 0xF - phase;
        }
        color = (phase << 4) | 0x10000;
    } else if (self->hp < 2) {
        phase = D_80141D00_glowPhase & 7;
        if (phase >= 4) {
            phase = 7 - phase;
        }
        color = (phase << 5) | 0x10000;
    }
    FinalGet_BossDraw_8013DB94(self, scale, color);
    self->posY = savedY;
    D_80141D00_glowPhase = (D_80141D00_glowPhase + 1) & 0xFF;
}
