#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void Zako_SpawnDeflectSpark_8005740C(Vec8 *arg0);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// // Deflected-hit sparks: effect 0x117 plus the Zako_SpawnDeflectSpark_8005740C burst at pos + offset; every caller pairs it with SE 0x67 on a Spike hit that does no damage
void Zako_SpawnDeflectSparks_8005746C(Zako *z, s32 dx, s32 dy, s32 dz) {
    Vec8 burstPos;
    Vec8 pos;

    func_800A3820(&pos, 0, 8);
    pos.vx = (u16)z->posX + dx;
    pos.vy = (u16)z->posY - dy;
    pos.vz = (u16)z->posZ + dz;
    burstPos = pos;
    Zako_SpawnDeflectSpark_8005740C(&burstPos);
    Effect_Spawn_80069918(0x117, &burstPos);
}
