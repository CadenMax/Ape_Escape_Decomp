#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800B27A8_successRateLabel[];
extern u8 D_800B2774_returnLabel[];
extern void Pause_DrawWobbleModel_800829C0(s32, s32);
extern s32 Save_StageStatus_80096660(s32);
extern void Font_DrawString_8008231C(u8 *, s32, s32, s32);
extern void Pause_DrawWindow_80081FAC(s32, s32, s32, s32);
extern s32 Save_CurrentScore_80098168(void);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Text_Print_8008DEA8(u8 *);

#define DIG(d) (((d) < 6) ? (d) + 0x6A : (d) + 0x74)

void Pause_HubStatusScreen_80082ACC(void) {
    u8 *buf;
    s32 len;
    s32 d;
    s32 t;
    s32 q;
    u8 *p2;
    Game *g = &D_800EC410_game;

    Pause_DrawWobbleModel_800829C0(0x114, 0x70);
    d = (s16)(g->coins / 10);
    buf = (u8 *)0x1F800000;

    if (d == 0) {
        buf[0] = 0xF;
        len = 1;
    } else {
        buf[0] = DIG(d);
        len = 2;
    }

    d = (s16)(D_800EC410_game.coins % 10);
    buf[1] = DIG(d);

    if (Save_StageStatus_80096660(0x18) > 0) {
        len += 3;
        buf[2] = 0x8D;
        buf[3] = 0x7A;
        buf[4] = 0x6A;
        buf[5] = 0;
    } else {
        buf[2] = 0;
    }

    Font_DrawString_8008231C(buf, 0x115 - len * 8, 0x84, 1);
    Pause_DrawWindow_80081FAC(0x1E, 0x1E, 0x130, 0xB0);
    Font_DrawString_8008231C(D_800B27A8_successRateLabel, 0x50, 0x50, 2);
    t = Save_CurrentScore_80098168();
    buf = (u8 *)0x1F800000;
    d = t % 10;
    t /= 10;
    buf[4] = DIG(d);
    buf[3] = 0xAC;
    d = t % 10;
    t /= 10;
    buf[2] = DIG(d);
    d = t % 10;
    t /= 10;
    buf[1] = DIG(d);
    d = t % 10;
    buf[0] = DIG(d);
    buf[5] = 0xBC;
    buf[6] = 0;
    if (buf[0] == 0x6A) {
        buf[0] = 0xF;
        if (buf[1] == 0x6A) {
            buf[1] = 0xF;
        }
    }

    Font_DrawString_8008231C(buf, 0x64, 0x64, 1);
    Font_DrawString_8008231C(D_800B2774_returnLabel + 2, 0x4A, 0xB4, 2);
    p2 = (u8 *)0x1F800000;
    p2[0] = 0xA;
    p2[1] = 9;
    p2[2] = 0;
    Text_SetPos_8008DE90(0x36, 0xB4);
    Text_Print_8008DEA8((u8 *)0x1F800000);
}
