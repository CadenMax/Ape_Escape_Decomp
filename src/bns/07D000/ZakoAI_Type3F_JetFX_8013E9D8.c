#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type3F_EmitJet_8013E97C(SVECTOR *arg0);

void ZakoAI_Type3F_JetFX_8013E9D8(Zako *arg0) {
    SVECTOR sp10;
    s16 a;
    s16 b;
    s32 x;
    s32 z;
    s32 dx;
    s32 dz;

    if (!(D_800EC410_game.frame & 1)) {
        a = arg0->dir.vx;
        b = arg0->dir.vz;
        x = (u16)arg0->posX - ((a * 0x23) >> 9);
        z = (u16)arg0->posZ - ((b * 0x23) >> 9);
        dx = (b * 0x41) >> 11;
        dz = ((-a) * 0x41) >> 11;
        sp10.vx = x + dx;
        sp10.vy = (arg0->posY + arg0->velY) - 0x12C;
        sp10.vz = z + dz;
        ZakoAI_Type3F_EmitJet_8013E97C(&sp10);
        sp10.vx = x - dx;
        sp10.vy = (arg0->posY + arg0->velY) - 0x12C;
        sp10.vz = z - dz;
        ZakoAI_Type3F_EmitJet_8013E97C(&sp10);
    }
}
