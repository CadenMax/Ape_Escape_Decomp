#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayer D_8013FC48_playersPl[];
extern GalaxyBody D_8013FDB0_ships[];

void GalaxyMonkey_ResetPlayer_8013AE5C(s32 player) {
    GalaxyPlayer *a;
    GalaxyBody *b;

    a = &D_8013FC48_playersPl[player];
    a->state = 0;
    b = &D_8013FDB0_ships[player];
    b->power = 0;
    a->lives = 3;
    a->score = 0;
}
