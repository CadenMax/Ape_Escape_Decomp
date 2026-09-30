#include "ctx.h"

/* IR1/IR2 written from general registers with the hazard nop between --
 * local, gte_extra.h style (the two-register form of gte_ldirv) */
#define gte_ldir12( r0, r1 ) __asm__ volatile ( \
        "mtc2   %0, $9;"                          \
        "nop;"                                    \
        "mtc2   %1, $10"                          \
        :                                         \
        : "r"( r0 ), "r"( r1 ) )

typedef struct {
    s16 x;
    s16 y;
    s16 pad4;
    s16 active;
    s32 pad8;
} Pickup;

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    u8 pad2C[0x54 - 0x2C];
    s32 unk54;
    u8 pad58[0x74 - 0x58];
} Player;

typedef struct {
    s32 unk0;
    u8 pad4[0x34];
} Score;

extern Score D_8013FC38_players[];
extern Pickup D_8013FD30_powerUps[];
extern Player D_8013FDB0_ships[];
extern u8 D_8013EF2C_str500[];

extern void GalaxyMonkey_SpawnScorePopup_8013829C(s32, s32, void *, s32);
extern void Sound_PlaySE_800878D0(s32);

void GalaxyMonkey_CollectPowerUps_8013BB00(s32 player) {
    Score *sc;
    Player *pl;
    Pickup *p;
    s32 px, py;
    s32 a, b;
    s32 i;
    Pickup *arr;

    pl = &D_8013FDB0_ships[player];
    arr = D_8013FD30_powerUps;
    px = pl->x;
    py = pl->y;
    for (i = 0; i < 5; i++) {
        if (arr[i].active != 0) {
            a = arr[i].x - px;
            b = arr[i].y - py;
            gte_ldir12(a, b);
            gte_sqr0();
            gte_ReadMac1(a);
            gte_ReadMac2(b);
            if (a + b < 0x9000) {
                if (arr[i].active == 1) {
                    if (pl->unk54 < 2) {
                        pl->unk54++;
                    } else {
                        GalaxyMonkey_SpawnScorePopup_8013829C((pl->x >> 3) + 0xC0, (pl->y >> 3) + 0x80, D_8013EF2C_str500, player);
                        sc = D_8013FC38_players;
                        sc[player + 1].unk0 += 500;
                    }
                }
                arr[i].active = 0;
                Sound_PlaySE_800878D0(0xD);
            }
        }
    }
}
