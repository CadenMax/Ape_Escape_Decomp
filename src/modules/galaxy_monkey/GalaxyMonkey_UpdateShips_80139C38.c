#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"



extern GalaxyPlayers D_8013FC38_players;
extern GalaxyBody D_8013FDB0_ships[2];
extern GalaxyPlayState D_8013F420_playState;
extern Game D_800EC410_game;

extern void GalaxyMonkey_RespawnShip_8013AEA4(s32);
extern void GalaxyMonkey_ShipFlyIn_8013B000(s32);
extern void GalaxyMonkey_CheckShipHits_80139FC0(s32);
extern void GalaxyMonkey_CollectPowerUps_8013BB00(s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void GalaxyMonkey_DrawShip_8013AF54(GalaxyBody *);
extern void GalaxyMonkey_SpawnPlayerShot_801396AC(s32 *, SVECTOR *, s32);
extern void GalaxyMonkey_SpawnPlayerShotTwin_80139734(s32 *, SVECTOR *, s32);
extern void GalaxyMonkey_SpawnPlayerShot3Way_801397CC(s32 *, SVECTOR *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void VectorNormal(VECTOR *, VECTOR *);

void GalaxyMonkey_UpdateShips_80139C38(void) {
    GalaxyPlayer *e;
    GalaxyBody *pl;
    GalaxyBody *p0;
    GalaxyBody *p1;
    VECTOR *v;
    s32 i;
    s32 dx, dy;
    s32 x, y;
    s32 x0, y0, x1, y1;

    s32 ex, ey;

    for (i = 0; i < 2; i++) {
        e = &D_8013FC38_players.pl[i];
        switch (e->state) {
        case 0:
            continue;
        case 1:
            GalaxyMonkey_RespawnShip_8013AEA4(i);
        case 2:
            GalaxyMonkey_ShipFlyIn_8013B000(i);
            continue;
        default:
            D_8013FC38_players.pl[i].level = D_8013F420_playState.level;
            GalaxyMonkey_CheckShipHits_80139FC0(i);
            GalaxyMonkey_CollectPowerUps_8013BB00(i);
            break;
        }

        pl = &D_8013FDB0_ships[i];
        dx = e->stick[2] >> 2;
        dy = e->stick[3] >> 2;
        x = pl->posX + dx;
        y = pl->posY + dy;

        if (D_8013F420_playState.mode != 1) {
            x = (x < -0x540) ? -0x540 : (x > 0x540) ? 0x540 : x;
            y = (y < -0x400) ? -0x400 : (y > 0x400) ? 0x400 : y;
        }

        pl->posX = x;
        pl->posY = y;
        pl->up.vx = Math_StepToward_800463C4(pl->up.vx, -dx << 7, 0x80);
        pl->up.vy = Math_StepToward_800463C4(pl->up.vy, -dy << 7, 0x80);

        if (pl->timer == 0 || (pl->timer & 1)) {
            GalaxyMonkey_DrawShip_8013AF54(pl);
        }

        if (e->aimMag >= 0x79 && !(D_800EC410_game.frame & 3)) {
            switch (pl->power) {
            case 0:
                GalaxyMonkey_SpawnPlayerShot_801396AC(&pl->posX, &e->aimDir, i + 1);
                break;
            case 1:
                GalaxyMonkey_SpawnPlayerShotTwin_80139734(&pl->posX, &e->aimDir, i + 1);
                break;
            case 2:
                GalaxyMonkey_SpawnPlayerShot3Way_801397CC(&pl->posX, &e->aimDir, i + 1);
                break;
            }

            Sound_PlaySE_800878D0(0x4F);
        }
    }

    if (D_8013FC38_players.pl[0].state >= 3 && D_8013FC38_players.pl[1].state >= 3) {
        v = (VECTOR *)0x1F800000;
        x0 = D_8013FDB0_ships[0].posX;
        y0 = D_8013FDB0_ships[0].posY;
        x1 = D_8013FDB0_ships[1].posX;
        y1 = D_8013FDB0_ships[1].posY;
        ex = x0 - x1;
        gte_ldir1(ex);
        ey = y0 - y1;
        gte_ldir2(ey);
        v->vz = 0;
        v->vy = ey;
        gte_sqr0_b();

        if (ex == 0 && ey == 0) {
            ex = 1;
        }

        v->vx = ex;
        gte_stmac12(ex, ey);

        if (ex + ey <= 0x23FFF) {
            VectorNormal(v, v);
            x0 = (x0 + x1) >> 1;
            y0 = (y0 + y1) >> 1;
            x1 = (v->vx * 0xC0) >> 12;
            y1 = (v->vy * 0xC0) >> 12;
            D_8013FDB0_ships[0].posX = x0 + x1;
            D_8013FDB0_ships[0].posY = y0 + y1;
            D_8013FDB0_ships[1].posX = x0 - x1;
            D_8013FDB0_ships[1].posY = y0 - y1;
        }
    }
}
