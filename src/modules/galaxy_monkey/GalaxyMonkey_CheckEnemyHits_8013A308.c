#include "ctx.h"
#include "galaxymonkey.h"

//  IR3, IR1, IR2 written from general registers in that order, hazard nops
// between -- local, gte_extra.h style (gte_ldirv writes IR1 first)
#define gte_ldir312( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $11;"                           \
        "nop;"                                      \
        "mtc2   %1, $9;"                            \
        "nop;"                                      \
        "mtc2   %2, $10"                            \
        :                                           \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )

typedef struct {
    s32 pts;
    void *str;
} Award;

extern GalaxyPlayers D_8013FC38_players;
extern Award D_8013F19C_enemyAwards[];
extern GalaxyTargets D_8013FC18_enemyTargets;
extern GalaxyShot *D_8013FD20_playerShots;

extern void GalaxyMonkey_SpawnScorePopup_8013829C(s32, s32, void *, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void GalaxyMonkey_SpawnPowerUp_8013B8F8(s32, s32 *, s16 *);
extern void Sound_PlaySE_800878D0(s32);

// Points per enemy type come from D_8013F19C_enemyAwards {points, text}: 200, 400, 800, 5024, 100.
void GalaxyMonkey_CheckEnemyHits_8013A308(GalaxyEnemy *o) {
    GalaxyBody *b;
    GalaxyShot *p;
    SVECTOR v;
    s32 x, y;
    s32 r;
    s32 i;
    s32 m3;
    s32 dx, dy;
    u32 c;

    b = &o->body;
    x = b->posX;
    y = b->posY;
    if ((u32)(x + 0xC00) > 0x1800 || y < -0x800 || y > 0x800) {
        o->type = 0;
        return;
    }

    r = b->radius;
    p = D_8013FD20_playerShots;
    for (i = 0; i < 24; i++, p++) {
        if (p->active == 0) {
            continue;
        }

        dx = p->x - x;
        dy = p->y - y;
        gte_ldir312(r, dx, dy);
        gte_sqr0();
        gte_stmacv(dx, dy, m3);

        if (dx + dy < m3) {
            p->active = 0;
            b->hit = 1;
            D_8013FC38_players.pl[p->owner - 1].score++;

            if (o->type == 1) {
                b->moveX += p->vel.v.vx >> 9;
                b->moveY += p->vel.v.vy >> 9;
            }

            if (--b->hits <= 0) {
                D_8013FC38_players.pl[p->owner - 1].score += D_8013F19C_enemyAwards[o->type - 1].pts;
                GalaxyMonkey_SpawnScorePopup_8013829C((b->posX >> 3) + 0xC0, (b->posY >> 3) + 0x80, D_8013F19C_enemyAwards[o->type - 1].str, p->owner - 1);
                o->type = 0;
                v.vx = b->posX >> 1;
                v.vy = b->posY >> 1;
                v.vz = b->posZ >> 1;
                Effect_Spawn_80069918(0x105, &v);
                c = D_8013FC18_enemyTargets.kills++;
                if ((c & 7) == 0) {
                    GalaxyMonkey_SpawnPowerUp_8013B8F8(1, &b->posX, &p->vel.v.vx);
                }

                Sound_PlaySE_800878D0(0x6E);
                return;
            }
        }
    }
}
