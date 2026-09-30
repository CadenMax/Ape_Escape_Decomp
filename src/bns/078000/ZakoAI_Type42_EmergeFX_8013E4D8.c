#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct {
    u8 unk0[0x54];
    u8 unk54[0x54];
} Thing;

extern Game D_800EC410_game;
extern Thing D_80141444_emergeRings[];

extern void func_800A3820(void *, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);

void ZakoAI_Type42_EmergeFX_8013E4D8(Zako *arg0, s32 arg1) {
    SVECTOR sp18;
    SVECTOR sp20;

    if ((D_800EC410_game.frame & 3) == 0) {
        func_800A3820(&sp20, 0, 8);
        sp20.vx = arg0->homeX;
        sp20.vy = arg0->homeY;
        sp20.vz = arg0->homeZ;
        sp18 = sp20;
        Effect_SpawnRings_800702E4(&sp18, D_80141444_emergeRings[arg1].unk0, 1, 0, 0);
        Effect_SpawnRings_800702E4(&sp18, D_80141444_emergeRings[arg1].unk54, 1, 0, 0);
    }
}
