#include "ctx.h"

typedef struct {
    u8 pad0[0x1D];
    u8 unk1D;
    u8 pad1E[0x38 - 0x1E];
    u32 score0;
    u8 pad3C[4];
    s16 n0;
    u8 pad42[0x55 - 0x42];
    u8 unk55;
    u8 pad56[0x70 - 0x56];
    u32 score1;
    u8 pad74[4];
    s16 n1;
} Pads;

typedef struct {
    u8 pad0[0x28];
    s32 hiscore;
} State;

extern Pads D_8013FC38_players;
extern State D_8013F420_playState;
extern u8 D_8013EEFC_strPlayer1[];
extern u8 D_8013EF08_strPlayer2[];
extern u8 D_8013EF14_strHighScore[];

extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);
extern void GalaxyMonkey_DrawSmallText_8013850C(s32, s32, u8 *, s32);
extern void GalaxyMonkey_DrawLifeIcon_8013B484(s32, s32);

void GalaxyMonkey_DrawHud_8013B18C(void) {
    u8 *buf = (u8 *)0x1F800000;
    u32 t, q;
    s32 st, sq;
    s32 i;
    s32 d;

    if (D_8013FC38_players.score0 > 99999999) {
        D_8013FC38_players.score0 = 99999999;
    }
    if (D_8013FC38_players.score1 > 99999999) {
        D_8013FC38_players.score1 = 99999999;
    }
    GalaxyMonkey_SetTextPalette_80138390(0);
    t = D_8013FC38_players.score0;
    buf[8] = 0;
    if (D_8013F420_playState.hiscore < t) {
        D_8013F420_playState.hiscore = t;
    }
    for (i = 7; i >= 0; i--) {
        d = t % 10;
        buf[i] = d + '0';
        t /= 10;
    }
    GalaxyMonkey_DrawText_801383A8(0x10, 0x1A, buf, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(1);
    GalaxyMonkey_DrawSmallText_8013850C(0x22, 0x12, D_8013EEFC_strPlayer1, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(1);
    t = D_8013FC38_players.score1;
    buf[8] = 0;
    if (D_8013F420_playState.hiscore < t) {
        D_8013F420_playState.hiscore = t;
    }
    for (i = 7; i >= 0; i--) {
        d = t % 10;
        buf[i] = d + '0';
        t /= 10;
    }
    GalaxyMonkey_DrawText_801383A8(0x106, 0x1A, buf, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(0);
    GalaxyMonkey_DrawSmallText_8013850C(0x118, 0x12, D_8013EF08_strPlayer2, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(2);
    st = D_8013F420_playState.hiscore;
    for (i = 7; i >= 0; i--) {
        d = st % 10;
        buf[i] = d + '0';
        st /= 10;
    }
    GalaxyMonkey_DrawText_801383A8(0x90, 0x1A, buf, 0x808080);
    GalaxyMonkey_DrawSmallText_8013850C(0x98, 0x12, D_8013EF14_strHighScore, 0x808080);
    if (D_8013FC38_players.unk1D) {
        for (i = 0; i < D_8013FC38_players.n0; i++) {
            GalaxyMonkey_DrawLifeIcon_8013B484(0x10 + i * 0x18, 0x24);
        }
    }
    if (D_8013FC38_players.unk55) {
        for (i = 0; i < D_8013FC38_players.n1; i++) {
            GalaxyMonkey_DrawLifeIcon_8013B484(0x150 - i * 0x18, 0x24);
        }
    }
}
