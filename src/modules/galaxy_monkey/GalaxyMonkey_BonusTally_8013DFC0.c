#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

extern GalaxyPlayers D_8013FC38_players;
extern GalaxyTally D_8013FD80_bonusTally;
extern GalaxyPlayState D_8013F420_playState;
extern Game D_800EC410_game;
extern s32 D_8013FCAC_pl1Level;
extern u8 D_8013EFE0_strBonus[];
extern u8 D_8013EFE8_strX[];
extern u8 D_8013EFEC_strLevel[];
extern u8 D_8013EFF4_strScore[];
extern u8 T_8013EAD0[];
extern u8 D_8013EAEC_str2P[];

extern void GalaxyMonkey_DrawPressToSkip_8013DB28(s32, s32);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);
extern void GalaxyMonkey_FormatNumber_8013DF34(s32, u8 *);
extern void GalaxyMonkey_DrawLifeIcon_8013B484(s32, s32);
extern void GalaxyMonkey_DrawSmallText_8013850C(s32, s32, u8 *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void GalaxyMonkey_DrawSegmentNumber_8013E978(s32, s32, s32);

s32 GalaxyMonkey_BonusTally_8013DFC0(void) {
    u8 *buf;
    s32 pad;
    s32 done;
    s32 ticked;
    s32 n;

    done = 1;
    buf = (u8 *)0x1F800000;
    pad = (D_8013FC38_players.held1 & D_8013FC38_players.changed1) | (D_8013FC38_players.held2 & D_8013FC38_players.changed2);

    if (D_8013FD80_bonusTally.step == 0) {
        D_8013FD80_bonusTally.livesBonus1 = D_8013FC38_players.pl[0].lives * 10000;
        D_8013FD80_bonusTally.livesBonus2 = D_8013FC38_players.pl[1].lives * 10000;
        D_8013FD80_bonusTally.levelBonus1 = D_8013FC38_players.pl[0].level * 1000;
        D_8013FD80_bonusTally.levelBonus2 = D_8013FC38_players.pl[1].level * 1000;
    }

    if (D_800EC410_game.frame & 0x20) {
        GalaxyMonkey_DrawPressToSkip_8013DB28(0xC8, 0xCA);
    }

    if (D_8013FD80_bonusTally.step < 0x7BC) {
        GalaxyMonkey_SetTextPalette_80138390(2);
        GalaxyMonkey_DrawText_801383A8(0xA2, 0x34, D_8013EFE0_strBonus, 0x808080);
        n = D_8013FC38_players.pl[0].level;
        if (n < 10) {
            buf[0] = n + '0';
            buf[1] = 0;
        } else {
            buf[2] = 0;
            buf[0] = n / 10 + '0';
            buf[1] = n % 10 + '0';
        }

        n = D_8013FCAC_pl1Level;
        if (n < 10) {
            buf[5] = n + '0';
            buf[6] = 0;
        } else {
            buf[7] = 0;
            buf[5] = n / 10 + '0';
            buf[6] = n % 10 + '0';
        }

        buf[11] = 0;
        buf[21] = 0;
        buf[10] = D_8013FC38_players.pl[0].lives + '0';
        buf[20] = D_8013FC38_players.pl[1].lives + '0';
        GalaxyMonkey_FormatNumber_8013DF34(D_8013FD80_bonusTally.livesBonus1, buf + 0x1E);
        GalaxyMonkey_FormatNumber_8013DF34(D_8013FD80_bonusTally.livesBonus2, buf + 0x28);
        GalaxyMonkey_FormatNumber_8013DF34(D_8013FD80_bonusTally.levelBonus1, buf + 0x32);
        GalaxyMonkey_FormatNumber_8013DF34(D_8013FD80_bonusTally.levelBonus2, buf + 0x3C);
        ticked = 0;

        if (D_8013F420_playState.joined & 1) {
            GalaxyMonkey_SetTextPalette_80138390(0);
            GalaxyMonkey_DrawText_801383A8(0xB4, 0x4A, T_8013EAD0, 0x808080);
            GalaxyMonkey_SetTextPalette_80138390(2);
            GalaxyMonkey_DrawLifeIcon_8013B484(0x50, 0x54);
            GalaxyMonkey_DrawSmallText_8013850C(0x70, 0x64, D_8013EFE8_strX, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0x50, 0x76, D_8013EFEC_strLevel, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0x80, 0x60, buf + 10, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0x98, 0x76, buf, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0xDC, 0x60, buf + 0x1E, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0xDC, 0x76, buf + 0x32, 0x808080);

            if (D_8013FD80_bonusTally.step >= 0xB5) {
                if (pad & 0x860) {
                    D_8013FC38_players.pl[0].score += D_8013FD80_bonusTally.livesBonus1 + D_8013FD80_bonusTally.levelBonus1;
                    D_8013FD80_bonusTally.livesBonus1 = 0;
                    D_8013FD80_bonusTally.levelBonus1 = 0;
                }

                if (D_8013FD80_bonusTally.livesBonus1 > 0) {
                    ticked = 1;
                    done = 0;
                    D_8013FD80_bonusTally.livesBonus1 -= 100;
                    D_8013FC38_players.pl[0].score += 100;
                }

                if (D_8013FD80_bonusTally.levelBonus1 > 0) {
                    ticked = 1;
                    done = 0;
                    D_8013FD80_bonusTally.levelBonus1 -= 100;
                    D_8013FC38_players.pl[0].score += 100;
                }
            } else {
                done = 0;
            }
        }

        if (D_8013F420_playState.joined & 2) {
            GalaxyMonkey_SetTextPalette_80138390(1);
            GalaxyMonkey_DrawText_801383A8(0xB4, 0x8C, D_8013EAEC_str2P, 0x808080);
            GalaxyMonkey_SetTextPalette_80138390(2);
            GalaxyMonkey_DrawLifeIcon_8013B484(0x50, 0x96);
            GalaxyMonkey_DrawSmallText_8013850C(0x70, 0xA6, D_8013EFE8_strX, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0x50, 0xB8, D_8013EFEC_strLevel, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0x80, 0xA2, buf + 20, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0x98, 0xB8, buf + 5, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0xDC, 0xA2, buf + 0x28, 0x808080);
            GalaxyMonkey_DrawText_801383A8(0xDC, 0xB8, buf + 0x3C, 0x808080);

            if (D_8013FD80_bonusTally.step >= 0xB5) {
                if (pad & 0x60) {
                    D_8013FC38_players.pl[1].score += D_8013FD80_bonusTally.livesBonus2 + D_8013FD80_bonusTally.levelBonus2;
                    D_8013FD80_bonusTally.livesBonus2 = 0;
                    D_8013FD80_bonusTally.levelBonus2 = 0;
                }

                if (D_8013FD80_bonusTally.livesBonus2 > 0) {
                    ticked = 1;
                    done = 0;
                    D_8013FD80_bonusTally.livesBonus2 -= 100;
                    D_8013FC38_players.pl[1].score += 100;
                }

                if (D_8013FD80_bonusTally.levelBonus2 > 0) {
                    ticked = 1;
                    done = 0;
                    D_8013FD80_bonusTally.levelBonus2 -= 100;
                    D_8013FC38_players.pl[1].score += 100;
                }
            } else {
                done = 0;
            }
        }

        if (ticked && (D_8013FD80_bonusTally.step & 1)) {
            Sound_PlaySE_800878D0(1);
        }

        if (done && D_8013FD80_bonusTally.step < 0x708) {
            D_8013FD80_bonusTally.step = 0x708;
        }

        if (D_8013FD80_bonusTally.step++ >= 0x709) {
            if (D_8013F420_playState.joined & 1) {
                D_8013FC38_players.pl[0].score += D_8013FD80_bonusTally.livesBonus1 + D_8013FD80_bonusTally.levelBonus1;
                D_8013FD80_bonusTally.livesBonus1 = 0;
                D_8013FD80_bonusTally.levelBonus1 = 0;
            }

            if (D_8013F420_playState.joined & 2) {
                D_8013FC38_players.pl[1].score += D_8013FD80_bonusTally.livesBonus2 + D_8013FD80_bonusTally.levelBonus2;
                D_8013FD80_bonusTally.livesBonus2 = 0;
                D_8013FD80_bonusTally.levelBonus2 = 0;
            }

            if (pad & 0x60) {
                D_8013FD80_bonusTally.step = 0x7BC;
            }
        }
    } else {
    GalaxyMonkey_SetTextPalette_80138390(2);
    GalaxyMonkey_DrawText_801383A8(0xA2, 0x34, D_8013EFF4_strScore, 0x808080);

    if (D_8013F420_playState.joined & 1) {
        GalaxyMonkey_SetTextPalette_80138390(0);
        GalaxyMonkey_DrawText_801383A8(0xB4, 0x4A, T_8013EAD0, 0x808080);
        GalaxyMonkey_DrawSegmentNumber_8013E978(0x66, 0x62, D_8013FC38_players.pl[0].score);
    }

    if (D_8013F420_playState.joined & 2) {
        GalaxyMonkey_SetTextPalette_80138390(1);
        GalaxyMonkey_DrawText_801383A8(0xB4, 0x8C, D_8013EAEC_str2P, 0x808080);
        GalaxyMonkey_DrawSegmentNumber_8013E978(0x66, 0xA4, D_8013FC38_players.pl[1].score);
    }

    if (pad & 0x60) {
        return 1;
    }
    }

    return 0;
}
