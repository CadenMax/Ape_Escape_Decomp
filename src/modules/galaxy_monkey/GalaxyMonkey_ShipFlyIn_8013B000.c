#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayer D_8013FC48_playersPl[];
extern GalaxyBody D_8013FDB0_ships[];

extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void GalaxyMonkey_DrawShip_8013AF54(GalaxyBody *);

void GalaxyMonkey_ShipFlyIn_8013B000(s32 player) {
    GalaxyPlayer *st;
    GalaxyBody *ship;
    s32 old;
    s32 next;
    s32 delta;

    st = &D_8013FC48_playersPl[player];
    ship = &D_8013FDB0_ships[player];

    switch (st->flyIn) {
    case 0:
        old = ship->posX;
        next = Math_StepToward_800463C4(old, 0, 0x10);
        if (old == next) {
            st->flyIn = 1;
        }

        ship->posX = next;
        break;
    case 1:
        delta = 0x200;

        if (player == 0) {
            delta = -0x200;
        }

        ship->posX = Math_StepToward_800463C4(ship->posX, delta, 0x10);
        ship->posY = Math_StepToward_800463C4(ship->posY, 0x3D8, 0x10);
        ship->posZ = Math_StepToward_800463C4(ship->posZ, 0xA40, 0x10);
        ship->dir.vx = Math_StepToward_800463C4(ship->dir.vx, 0, 0x3F);
        ship->dir.vy = Math_StepToward_800463C4(ship->dir.vy, -0x1000, 0x3F);
        ship->dir.vz = Math_StepToward_800463C4(ship->dir.vz, 0, 0x3F);
        ship->up.vx = Math_StepToward_800463C4(ship->up.vx, 0, 0x3F);
        ship->up.vy = Math_StepToward_800463C4(ship->up.vy, 0, 0x3F);
        ship->up.vz = Math_StepToward_800463C4(ship->up.vz, 0x1000, 0x3F);

        if (ship->posZ == 0xA40) {
            st->state = 3;
            ship->timer = 0xB4;
        }
        break;
    default:
        return;
    }

    GalaxyMonkey_DrawShip_8013AF54(ship);
}
