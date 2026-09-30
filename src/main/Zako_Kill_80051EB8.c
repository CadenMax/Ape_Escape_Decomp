#include "ctx.h"
#include "game.h"
#include "zako.h"

typedef struct UnkEntry80051EB8 {
    u8 pad0[0x16];
    u8 unk16;
    u8 pad17[0x9];
} UnkEntry80051EB8;

extern Game D_800EC410_game;
extern UnkEntry80051EB8 *D_800E7894;

extern void Zako_DisableCollision_80051E54(Zako *);

void Zako_Kill_80051EB8(Zako *arg0, s32 arg1) {
    if (arg1 != 0) {
        D_800EC410_game.zakoKills++;
    }
    arg0->status = 1;
    arg0->flags.w &= ~0x10;
    Zako_DisableCollision_80051E54(arg0);
    if (arg0->spawner != 0xFF) {
        D_800E7894[arg0->spawner].unk16 = 0;
    }
}
