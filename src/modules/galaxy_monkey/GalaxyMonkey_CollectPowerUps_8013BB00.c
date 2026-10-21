#include "ctx.h"
#include "galaxymonkey.h"

//  IR1/IR2 written from general registers with the hazard nop between --
// local, gte_extra.h style (the two-register form of gte_ldirv)
#define gte_ldir12( r0, r1 ) __asm__ volatile ( \
        "mtc2   %0, $9;"                          \
        "nop;"                                    \
        "mtc2   %1, $10"                          \
        :                                         \
        : "r"( r0 ), "r"( r1 ) )

extern GalaxyPlayers D_8013FC38_players;
extern GalaxyPowerUp D_8013FD30_powerUps[];
extern GalaxyBody D_8013FDB0_ships[];
extern u8 D_8013EF2C_str500[];

extern void GalaxyMonkey_SpawnScorePopup_8013829C(s32, s32, void *, s32);
extern void Sound_PlaySE_800878D0(s32);

void GalaxyMonkey_CollectPowerUps_8013BB00(s32 player) {
    GalaxyBody *pl;
    GalaxyPowerUp *p;
    s32 px, py;
    s32 a, b;
    s32 i;
    GalaxyPowerUp *arr;

    pl = &D_8013FDB0_ships[player];
    arr = D_8013FD30_powerUps;
    px = pl->posX;
    py = pl->posY;

    for (i = 0; i < 5; i++) {
        if (arr[i].kind != 0) {
            a = arr[i].x - px;
            b = arr[i].y - py;
            gte_ldir12(a, b);
            gte_sqr0();
            gte_ReadMac1(a);
            gte_ReadMac2(b);

            if (a + b < 0x9000) {
                if (arr[i].kind == 1) {
                    if (pl->power < 2) {
                        pl->power++;
                    } else {
                        GalaxyMonkey_SpawnScorePopup_8013829C((pl->posX >> 3) + 0xC0, (pl->posY >> 3) + 0x80, D_8013EF2C_str500, player);
                        D_8013FC38_players.pl[player].score += 500;
                    }
                }

                arr[i].kind = 0;
                Sound_PlaySE_800878D0(0xD);
            }
        }
    }
}
