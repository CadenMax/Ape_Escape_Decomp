#include "ctx.h"
#include "game.h"



typedef struct {
    u8 pad0[0xD];
    u8 state;
    u8 padE[0x12 - 0xE];
    s8 dx;
    s8 dy;
    u8 pad14[0x1C - 0x14];
    SVECTOR unk1C;
    u8 pad24[0x26 - 0x24];
    s16 unk26;
} Entry;

typedef struct {
    s32 w[4];
    Entry e;
} Pad;

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    u8 pad2C[0x4C - 0x2C];
    u16 timer;
    u8 pad4E[0x54 - 0x4E];
    s32 mode;
    u8 pad58[0x68 - 0x58];
    s16 rx;
    s16 ry;
    u8 pad6C[0x74 - 0x6C];
} Player;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0x22 - 0x14];
    s16 unk22;
} Struct8013F420;

extern Pad D_8013FC38_players[];
extern Player D_8013FDB0_ships[];
extern Struct8013F420 D_8013F420_playState;
extern Game D_800EC410_game;

extern void GalaxyMonkey_RespawnShip_8013AEA4(s32);
extern void GalaxyMonkey_ShipFlyIn_8013B000(s32);
extern void GalaxyMonkey_CheckShipHits_80139FC0(s32);
extern void GalaxyMonkey_CollectPowerUps_8013BB00(s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void GalaxyMonkey_DrawShip_8013AF54(Player *);
extern void GalaxyMonkey_SpawnPlayerShot_801396AC(s32 *, SVECTOR *, s32);
extern void GalaxyMonkey_SpawnPlayerShotTwin_80139734(s32 *, SVECTOR *, s32);
extern void GalaxyMonkey_SpawnPlayerShot3Way_801397CC(s32 *, SVECTOR *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_800301D0(VECTOR *, VECTOR *);

void GalaxyMonkey_UpdateShips_80139C38(void) {
    Entry *e;
    Player *pl;
    Player *p0;
    Player *p1;
    VECTOR *v;
    s32 i;
    s32 dx, dy;
    s32 x, y;
    s32 x0, y0, x1, y1;

    s32 ex, ey;

    for (i = 0; i < 2; i++) {
        e = &D_8013FC38_players[i].e;
        switch (e->state) {
        case 0:
            continue;
        case 1:
            GalaxyMonkey_RespawnShip_8013AEA4(i);
        case 2:
            GalaxyMonkey_ShipFlyIn_8013B000(i);
            continue;
        default:
            D_8013FC38_players[i].w[15] = D_8013F420_playState.unk10;
            GalaxyMonkey_CheckShipHits_80139FC0(i);
            GalaxyMonkey_CollectPowerUps_8013BB00(i);
            break;
        }
        pl = &D_8013FDB0_ships[i];
        dx = e->dx >> 2;
        dy = e->dy >> 2;
        x = pl->x + dx;
        y = pl->y + dy;
        if (D_8013F420_playState.unk22 != 1) {
            x = (x < -0x540) ? -0x540 : (x > 0x540) ? 0x540 : x;
            y = (y < -0x400) ? -0x400 : (y > 0x400) ? 0x400 : y;
        }
        pl->x = x;
        pl->y = y;
        pl->rx = Math_StepToward_800463C4(pl->rx, -dx << 7, 0x80);
        pl->ry = Math_StepToward_800463C4(pl->ry, -dy << 7, 0x80);
        if (pl->timer == 0 || (pl->timer & 1)) {
            GalaxyMonkey_DrawShip_8013AF54(pl);
        }
        if (e->unk26 >= 0x79 && !(D_800EC410_game.frame & 3)) {
            switch (pl->mode) {
            case 0:
                GalaxyMonkey_SpawnPlayerShot_801396AC(&pl->x, &e->unk1C, i + 1);
                break;
            case 1:
                GalaxyMonkey_SpawnPlayerShotTwin_80139734(&pl->x, &e->unk1C, i + 1);
                break;
            case 2:
                GalaxyMonkey_SpawnPlayerShot3Way_801397CC(&pl->x, &e->unk1C, i + 1);
                break;
            }
            Sound_PlaySE_800878D0(0x4F);
        }
    }
    if (D_8013FC38_players[0].e.state >= 3 && D_8013FC38_players[1].e.state >= 3) {
        v = (VECTOR *)0x1F800000;
        x0 = D_8013FDB0_ships[0].x;
        y0 = D_8013FDB0_ships[0].y;
        x1 = D_8013FDB0_ships[1].x;
        y1 = D_8013FDB0_ships[1].y;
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
            func_800301D0(v, v);
            x0 = (x0 + x1) >> 1;
            y0 = (y0 + y1) >> 1;
            x1 = (v->vx * 0xC0) >> 12;
            y1 = (v->vy * 0xC0) >> 12;
            D_8013FDB0_ships[0].x = x0 + x1;
            D_8013FDB0_ships[0].y = y0 + y1;
            D_8013FDB0_ships[1].x = x0 - x1;
            D_8013FDB0_ships[1].y = y0 - y1;
        }
    }
}
