#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct {
    u8 ring0[0x54];                     // first ring template (0x54 bytes)
    u8 ring1[0x54];                     // second ring template (0x54 bytes)
} Thing;

extern Game D_800EC410_game;
extern Thing D_80141444_emergeRings[];

extern void func_800A3820(void *, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);

void ZakoAI_Type42_EmergeFX_8013E4D8(Zako *z, s32 i) {
    SVECTOR pos;
    SVECTOR v;

    if ((D_800EC410_game.frame & 3) == 0) {
        func_800A3820(&v, 0, 8);
        v.vx = z->homeX;
        v.vy = z->homeY;
        v.vz = z->homeZ;
        pos = v;
        Effect_SpawnRings_800702E4(&pos, D_80141444_emergeRings[i].ring0, 1, 0, 0);
        Effect_SpawnRings_800702E4(&pos, D_80141444_emergeRings[i].ring1, 1, 0, 0);
    }
}
