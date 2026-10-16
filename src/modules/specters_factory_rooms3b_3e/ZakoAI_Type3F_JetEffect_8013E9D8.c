#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type3F_EmitJet_8013E97C(SVECTOR *arg0);

void ZakoAI_Type3F_JetEffect_8013E9D8(Zako *self) {
    SVECTOR pos;
    s16 a;
    s16 b;
    s32 x;
    s32 z;
    s32 dx;
    s32 dz;

    if (!(D_800EC410_game.frame & 1)) {
        a = self->dir.vx;
        b = self->dir.vz;
        x = (u16)self->posX - ((a * 0x23) >> 9);
        z = (u16)self->posZ - ((b * 0x23) >> 9);
        dx = (b * 0x41) >> 11;
        dz = ((-a) * 0x41) >> 11;
        pos.vx = x + dx;
        pos.vy = (self->posY + self->velY) - 0x12C;
        pos.vz = z + dz;
        ZakoAI_Type3F_EmitJet_8013E97C(&pos);
        pos.vx = x - dx;
        pos.vy = (self->posY + self->velY) - 0x12C;
        pos.vz = z - dz;
        ZakoAI_Type3F_EmitJet_8013E97C(&pos);
    }
}
