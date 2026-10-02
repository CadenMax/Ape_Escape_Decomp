#include "ctx.h"
#include "tvtowerboss.h"

typedef struct Rect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern u8 D_80143850_hitRing[];

extern void *func_800A3820(void *, int, int);
extern void Effect_SpawnRings_800702E4(Rect *, void *, int, int, Rect *);
extern void TVTower_SpawnSmoke8_8013DE24(Rect *);
extern void Sound_PlaySE_800878D0(int);

void TVTower_Boss_FireFX_80140A90(TVBossActor *ent, int arg1, int arg2) {
    Rect dir;
    Rect sp20;
    Rect pos;

    func_800A3820(&sp20, 0, 8);
    sp20.x = ent->dir.vx;
    sp20.w = ent->dir.vz;
    dir = sp20;
    func_800A3820(&pos, 0, 8);
    pos.x = (s16)ent->posX + ent->dir.vx / 4;
    pos.y = (s16)ent->posY - 0xA0;
    pos.w = (s16)ent->posZ + ent->dir.vz / 4;
    sp20 = pos;
    if (ent->pitch > 0) {
        sp20.y += ent->pitch;
    }
    Effect_SpawnRings_800702E4(&sp20, D_80143850_hitRing, 1, 0, &dir);
    TVTower_SpawnSmoke8_8013DE24(&sp20);
    TVTower_SpawnSmoke8_8013DE24(&sp20);
    Sound_PlaySE_800878D0(0x27);
    Sound_PlaySE_800878D0(0x28);
}
