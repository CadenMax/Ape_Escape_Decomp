#include "ctx.h"
#include "galaxymonkey.h"

#define gte_ldir12( r0, r1 ) __asm__ volatile ( \
        "mtc2   %0, $9;"                        \
        "nop;"                                  \
        "mtc2   %1, $10"                        \
        :                                       \
        : "r"( r0 ), "r"( r1 ) )

#define gte_stmac12( r0, r1 ) __asm__ volatile ( \
        "mfc2   %0, $25;"                        \
        "mfc2   %1, $26"                         \
        : "=r"( r0 ), "=r"( r1 ) )

#define gte_ldirv( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $9;"                           \
        "nop;"                                     \
        "mtc2   %1, $10;"                          \
        "nop;"                                     \
        "mtc2   %2, $11"                           \
        :                                          \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_stmacv( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $25;"                           \
        "mfc2   %1, $26;"                           \
        "mfc2   %2, $27"                            \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )

extern GalaxyBody D_8013FDB0_ships[];
extern GalaxyShot *D_8013FD20_playerShots;
extern GalaxyShot *D_8013FD24_enemyShots;
extern GalaxyEnemy D_8013F458_enemies[];

extern void Effect_Spawn_80069918(s32, void *);
extern void GalaxyMonkey_Vibrate_8013E8AC(s32, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void GalaxyMonkey_RespawnShip_8013AEA4(s32);

void GalaxyMonkey_CheckShipHits_80139FC0(s32 idx) {
    GalaxyBody *pl;
    GalaxyShot *p;
    GalaxyEnemy *o;
    SVECTOR *v;
    s32 x, y;
    s32 i;
    s32 dx, dy, r;

    pl = &D_8013FDB0_ships[idx];
    if (pl->timer != 0) {
        pl->timer--;
        return;
    }

    p = D_8013FD20_playerShots;
    x = pl->posX;
    y = pl->posY;

    for (i = 0; i < 24; i++, p++) {
        if (p->active == 0) {
            continue;
        }

        if (p->owner == idx + 1) {
            continue;
        }

        dx = p->x - x;
        dy = p->y - y;
        gte_ldir12(dx, dy);
        gte_sqr0();
        gte_stmac12(dx, dy);

        if (dx + dy > 0x8FFF) {
            continue;
        }

        p->active = 0;
        Effect_Spawn_80069918(0x10A, p);
        GalaxyMonkey_Vibrate_8013E8AC(idx, 0, 1, 1);
    }

    p = D_8013FD24_enemyShots;
    for (i = 0; i < 32; i++, p++) {
        if (p->active == 0) {
            continue;
        }

        dx = p->x - x;
        dy = p->y - y;
        gte_ldir12(dx, dy);
        gte_sqr0();
        gte_stmac12(dx, dy);

        if (dx + dy < 0x4000) {
            p->active = 0;
            p->x = p->x >> 1;
            p->y = p->y >> 1;
            p->z = p->z >> 1;
            Effect_Spawn_80069918(0x102, p);
            GalaxyMonkey_Vibrate_8013E8AC(idx, 1, 200, 15);
            GalaxyMonkey_Vibrate_8013E8AC(idx, 0, 1, 5);
            Sound_PlaySE_800878D0(0x6C);
            GalaxyMonkey_RespawnShip_8013AEA4(idx);
            return;
        }
    }

    o = D_8013F458_enemies;
    for (i = 0; i < 16; i++, o++) {
        if (o->type == 0) {
            continue;
        }

        dx = o->body.posX - x;
        dy = o->body.posY - y;
        r = o->body.radius;
        gte_ldirv(dx, dy, r);
        gte_sqr0();
        gte_stmacv(dx, dy, r);

        if (dx + dy < r) {
            v = (SVECTOR *)0x1F800000;
            v->vx = x >> 1;
            v->vy = y >> 1;
            v->vz = 0x520;
            Effect_Spawn_80069918(0x102, v);
            Sound_PlaySE_800878D0(0x6C);
            GalaxyMonkey_Vibrate_8013E8AC(idx, 1, 200, 15);
            GalaxyMonkey_Vibrate_8013E8AC(idx, 0, 1, 5);
            GalaxyMonkey_RespawnShip_8013AEA4(idx);
            return;
        }
    }
}
