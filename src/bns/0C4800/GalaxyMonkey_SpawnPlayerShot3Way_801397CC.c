#include "ctx.h"

/* VXY0/VZ0 loaded through $t0 with lw + mtc2 (not lwc2) -- local, gte_extra.h style */
#define gte_ldv0_t0( r0 ) __asm__ volatile ( \
        "lw     $8, %0;"                      \
        "nop;"                                \
        "mtc2   $8, $0;"                      \
        "lw     $8, %1;"                      \
        "nop;"                                \
        "mtc2   $8, $1"                       \
        :                                     \
        : "m"( (r0)->vx ), "m"( (r0)->vz )    \
        : "$8" )

/* IR1-IR3 read into general registers */
#define gte_stirv( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $9;"                           \
        "mfc2   %1, $10;"                          \
        "mfc2   %2, $11"                           \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )

typedef struct {
    u8 pad[0x20];
    SVECTOR v;
} Scratch;

extern void GalaxyMonkey_SpawnPlayerShot_801396AC(void *arg0, SVECTOR *arg1, void *arg2);
extern void GalaxyMonkey_SetSpreadRotation_80139880(s32 arg0);

void GalaxyMonkey_SpawnPlayerShot3Way_801397CC(void *arg0, SVECTOR *arg1, void *arg2) {
    Scratch *s;
    s32 i;
    s32 x, y, z;

    s = (Scratch *)0x1F800000;
    GalaxyMonkey_SpawnPlayerShot_801396AC(arg0, arg1, arg2);
    for (i = 1; i >= 0; i--) {
        GalaxyMonkey_SetSpreadRotation_80139880(i);
        gte_ldv0_t0(arg1);
        gte_rtv0();
        gte_stirv(x, y, z);
        s->v.vx = x;
        s->v.vy = y;
        s->v.vz = z;
        GalaxyMonkey_SpawnPlayerShot_801396AC(arg0, &s->v, arg2);
    }
}
