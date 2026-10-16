#include "ctx.h"
#include "galaxymonkey.h"

extern u8 D_8013FC55_pl0State;
extern GalaxyBody D_8013FDB0_ships[2];
extern s16 D_8013F442_playMode;

void GalaxyMonkey_HowToInitShip_8013D560(void) {
    D_8013FC55_pl0State = 3;
    D_8013FDB0_ships[0].posZ = 0xA40;
    D_8013FDB0_ships[0].dir.vy = 0x1000;
    D_8013FDB0_ships[0].up.vz = 0x1000;
    D_8013FDB0_ships[0].posX = 0;
    D_8013FDB0_ships[0].posY = 0;
    D_8013FDB0_ships[0].dir.vx = 0;
    D_8013FDB0_ships[0].dir.vz = 0;
    D_8013FDB0_ships[0].up.vx = 0;
    D_8013FDB0_ships[0].up.vy = 0;
    D_8013F442_playMode = 1;
}
