#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayer D_8013FC48_playersPl[];
extern GalaxyBody D_8013FDB0_ships[];

void GalaxyMonkey_RespawnShip_8013AEA4(s32 player) {
    s32 y;
    GalaxyPlayer *st;
    GalaxyBody *ship;

    ship = &D_8013FDB0_ships[player];
    st = &D_8013FC48_playersPl[player];
    if (st->lives <= 0) {
        st->state = 0;
        return;
    }

    st->lives -= 1;
    ship->power = 0;

    if (player == 0) {
        ship->posX = 0x1F4;
        y = 0x12C;
    } else {
        ship->posX = -0x1F4;
        y = -0x3C;
    }

    ship->posY = y;
    ship->posZ = 0x3D8;
    ship->up.vy = 0x1000;
    ship->dir.vz = -0x1000;
    ship->up.vx = 0;
    ship->up.vz = 0;
    ship->dir.vx = 0;
    ship->dir.vy = 0;
    st->state = 2;
    st->flyIn = 0;
}
