#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern void *memset(void *dst, s32 val, s32 len);
extern void Zako_SpawnDeflectRing_8005740C(Vec8 *arg0);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Deflected-hit sparks: the Zako_SpawnDeflectRing_8005740C ring burst, then effect 0x117, at pos + (dx, -dy, dz); every caller pairs it with SE 0x67 on an attack hit (contact kind 0xB) that does no damage
void Zako_SpawnDeflectSparks_8005746C(Zako *z, s32 dx, s32 dy, s32 dz) {
    Vec8 burstPos;
    Vec8 pos;

    memset(&pos, 0, 8);
    pos.vx = (u16)z->posX + dx;
    pos.vy = (u16)z->posY - dy;
    pos.vz = (u16)z->posZ + dz;
    burstPos = pos;
    Zako_SpawnDeflectRing_8005740C(&burstPos);
    Effect_Spawn_80069918(0x117, &burstPos);
}
