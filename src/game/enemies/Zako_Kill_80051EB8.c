#include "ctx.h"
#include "game.h"
#include "zako.h"

typedef struct UnkEntry80051EB8 {
    u8 pad0[0x16];
    u8 spawned;                         // cleared when the zako dies
    u8 pad17[0x9];
} UnkEntry80051EB8;

extern Game D_800EC410_game;
extern UnkEntry80051EB8 *D_800E7894_zakoSpawnPoints;

extern void Zako_DisableCollision_80051E54(Zako *);

void Zako_Kill_80051EB8(Zako *z, s32 countKill) {
    if (countKill != 0) {
        D_800EC410_game.zakoKills++;
    }

    z->status = 1;
    z->flags.w &= ~0x10;
    Zako_DisableCollision_80051E54(z);

    if (z->spawner != 0xFF) {
        D_800E7894_zakoSpawnPoints[z->spawner].spawned = 0;
    }
}
