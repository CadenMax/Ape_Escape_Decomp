#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_80144418_emergeRings[];

extern void func_800A3820(void *dst, s32 val, s32 len);
extern void Effect_SpawnRings_800702E4(SVECTOR *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);

void ZakoAI_Type42_EmergeFX_8013FE00(Zako *arg0, s32 arg1) {
    SVECTOR sp18;
    SVECTOR sp20;

    if ((D_800EC410_game.frame & 3) == 0) {
        func_800A3820(&sp20, 0, 8);
        sp20.vx = arg0->homeX;
        sp20.vy = arg0->homeY;
        sp20.vz = arg0->homeZ;
        sp18 = sp20;
        Effect_SpawnRings_800702E4(&sp18, &D_80144418_emergeRings[arg1 * 0xA8], 1, 0, 0);
        Effect_SpawnRings_800702E4(&sp18, &D_80144418_emergeRings[arg1 * 0xA8 + 0x54], 1, 0, 0);
    }
}
