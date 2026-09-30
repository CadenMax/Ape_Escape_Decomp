#include "ctx.h"

/* IR3, IR1, IR2 written from general registers in that order, hazard nops
 * between -- local, gte_extra.h style (gte_ldirv writes IR1 first) */
#define gte_ldir312( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $11;"                           \
        "nop;"                                      \
        "mtc2   %1, $9;"                            \
        "nop;"                                      \
        "mtc2   %2, $10"                            \
        :                                           \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )

typedef struct {
    s16 x;
    s16 y;
    s16 pad4;
    u8 owner;
    u8 active;
    s16 vx;
    s16 vy;
} Particle;

typedef struct {
    s32 unk0[14];
} Score;

typedef struct {
    s32 pts;
    void *str;
} Award;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Counter;

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    s32 vx;
    s32 vy;
    u8 pad38[0x44 - 0x38];
    s16 radius;
    s16 pad46;
    s16 hits;
    u8 hit;
} Body;

typedef struct {
    s32 state;
    Body b;
} Obj;

extern Score D_8013FC38_players[];
extern Award D_8013F19C_enemyAwards[];
extern Counter D_8013FC18_enemyTargets;
extern Particle *D_8013FD20_playerShots;

extern void GalaxyMonkey_SpawnScorePopup_8013829C(s32, s32, void *, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void GalaxyMonkey_SpawnPowerUp_8013B8F8(s32, s32 *, s16 *);
extern void Sound_PlaySE_800878D0(s32);

// Points per enemy type come from D_8013F19C_enemyAwards {points, text}: 200, 400, 800, 5024, 100.
void GalaxyMonkey_CheckEnemyHits_8013A308(Obj *o) {
    Body *b;
    Particle *p;
    SVECTOR v;
    s32 x, y;
    s32 r;
    s32 i;
    s32 m3;
    s32 dx, dy;
    u32 c;

    b = &o->b;
    x = b->x;
    y = b->y;
    if ((u32)(x + 0xC00) > 0x1800 || y < -0x800 || y > 0x800) {
        o->state = 0;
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
            D_8013FC38_players[p->owner - 1].unk0[14]++;
            if (o->state == 1) {
                b->vx += p->vx >> 9;
                b->vy += p->vy >> 9;
            }
            if (--b->hits <= 0) {
                D_8013FC38_players[p->owner - 1].unk0[14] += D_8013F19C_enemyAwards[o->state - 1].pts;
                GalaxyMonkey_SpawnScorePopup_8013829C((b->x >> 3) + 0xC0, (b->y >> 3) + 0x80, D_8013F19C_enemyAwards[o->state - 1].str, p->owner - 1);
                o->state = 0;
                v.vx = b->x >> 1;
                v.vy = b->y >> 1;
                v.vz = b->z >> 1;
                Effect_Spawn_80069918(0x105, &v);
                c = D_8013FC18_enemyTargets.unk18++;
                if ((c & 7) == 0) {
                    GalaxyMonkey_SpawnPowerUp_8013B8F8(1, &b->x, &p->vx);
                }
                Sound_PlaySE_800878D0(0x6E);
                return;
            }
        }
    }
}
