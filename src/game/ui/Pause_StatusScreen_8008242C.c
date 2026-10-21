#include "ctx.h"
#include "game.h"

typedef struct Sprt {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct DrTpage {
    u32 tag;
    u32 code;
} DrTpage;

extern Game D_800EC410_game;
extern u8 D_800B2718_digitChars[];
extern u8 D_800B2774_returnLabel[];
extern u8 D_800B2780_stageLabel[];
extern u8 D_800B2788_bestTimeLabel[];
extern u8 D_800B279C_targetTimeLabel[];
extern u8 D_800B27BC_ultraTimeLabel[];
extern u8 D_800F4518_stageName[];

extern s32 Save_StageStatus_80096660(s32);
extern void Pause_DrawWobbleModel_800829C0(s32, s32);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 Save_StageCoins_80098090(s32);
extern void Font_DrawString_8008231C(u8 *, s32, s32, s32);
extern void Pause_DrawWindow_80081FAC(s32, s32, s32, s32);
extern s32 Font_StringWidth_800822C4(u8 *);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Text_Print_8008DEA8(u8 *);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern s32 TimeAttack_RankTimes_80097F40(s32);
extern void Hud_DrawRankIcon_8005F6BC(s32, s32, s32, s32);

#define DIG(d) (((d) < 6) ? (d) + 0x6A : (d) + 0x74)

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
// Draws the pause STATUS page: the monkey icons, the coin count, the era-level number and stage name,
// the best time with its rank icon, and the Time Attack target or ultra time when set.
// Pause_Run uses Pause_HubStatusScreen_80082ACC instead when stageKind (D_800EC410_game+0x812A) == 0xD.
void Pause_StatusScreen_8008242C(void) {
    Game *g;
    Game *g2;
    Sprt *sp;
    DrTpage *dr;
    u32 *ot;
    s32 i;
    s32 v;
    s32 a;
    s32 b;
    s32 d;
    u8 *buf;
    u8 *b2;

    sp = (Sprt *)D_800EC410_game.prim;
    ot = D_800EC410_game.ot;

    for (i = 0; i < D_800EC410_game.stageMonkeys; i++) {
        sp->x0 = (i % 8) * 24 + 0x1E;
        sp->y0 = (i / 8) * 24 + 0x66;
        sp->w = 0x20;
        sp->h = 0x20;

        if (i < D_800EC410_game.monkeysCaught) {
            ((u8 *)sp)[3] = 4;
            sp->code = 0x67;
            v = 0x60;

            if (D_800EC410_game.frame % 10 >= 6) {
                v = 0x40;
            }

            sp->u0 = 0x80;
            sp->v0 = v;
            sp->clut = 0x3A3F;
        } else {
            if (i >= D_800EC410_game.monkeysToCatch && (Save_StageStatus_80096660(D_800EC410_game.stage) <= 0 || D_800EC410_game.clearStatus == 2)) {
                *(u32 *)&sp->r0 = 0x101010;
                ((u8 *)sp)[3] = 4;
                sp->code = 0x64;
            } else {
                ((u8 *)sp)[3] = 4;
                sp->code = 0x67;
            }

            v = 0x60;

            if (D_800EC410_game.frame % 10 >= 6) {
                v = 0x40;
            }

            sp->u0 = 0xA0;
            sp->v0 = v;
            sp->clut = 0x3A7F;
        }

        addp(ot, sp);
        sp++;
    }

    ((u8 *)sp)[3] = 1;
    ((DrTpage *)sp)->code = 0xE100020F;
    addp(ot, sp);
    sp = (Sprt *)((u8 *)sp + 8);
    D_800EC410_game.prim = (u8 *)sp;
    Pause_DrawWobbleModel_800829C0(0x114, 0xB4);
    buf = (u8 *)0x1F800000;

    switch (D_800EC410_game.stage) {
    case 7:
        b = 5;
        a = (Save_RaceFlags_80096590(0x13) & 0x10) ? b : 0;
        break;
    case 0xE:
        b = 5;
        a = (Save_RaceFlags_80096590(0x24) & 0x10) ? b : 0;
        break;
    default:
        a = Save_StageCoins_80098090(D_800EC410_game.stage);
        b = D_800EC410_game.stageCoins;
        break;
    }

    d = a / 10;
    buf[0] = d + 0x6A;
    d = a - d * 10;
    buf[1] = DIG(d);
    buf[2] = 0x8D;
    d = b / 10;
    buf[3] = d + 0x6A;
    d = b - d * 10;
    buf[4] = DIG(d);
    buf[5] = 0;
    Font_DrawString_8008231C(buf, 0xF1, 0xAC, 1);
    Pause_DrawWindow_80081FAC(0x1E, 0x1E, 0x140, 0xB0);
    Font_DrawString_8008231C(D_800B2774_returnLabel + 2, 0x4A, 0xB4, 2);
    Font_DrawString_8008231C(D_800B2780_stageLabel, 0x36, 0x40, 2);
    Font_DrawString_8008231C(D_800B2788_bestTimeLabel, 0x112 - (Font_StringWidth_800822C4(D_800B2788_bestTimeLabel) >> 1), 0x40, 2);
    b2 = (u8 *)0x1F800000;
    b2[0] = D_800B2718_digitChars[(g = &D_800EC410_game)->selEra + 1];
    b2[1] = 0x8B;
    b2[2] = D_800B2718_digitChars[g->selStage + 1];
    b2[3] = 0;
    Font_DrawString_8008231C(b2, 0x7C, 0x40, 2);
    b2[0] = 0xA;
    b2[1] = 9;
    b2[2] = 0;
    Text_SetPos_8008DE90(0x36, 0xB4);
    Text_Print_8008DEA8((u8 *)0x1F800000);

    if (g->nextRankTime != -1) {
        Font_DrawString_8008231C(D_800B279C_targetTimeLabel, 0x112 - (Font_StringWidth_800822C4(D_800B279C_targetTimeLabel) >> 1), 0x72, 2);
        Hud_DrawTime_8005F9A8(0xF6, 0x8C, g->nextRankTime);
        Hud_DrawRankIcon_8005F6BC(0xDE, 0x84, g->nextRankTime, TimeAttack_RankTimes_80097F40(g->stage));
    } else if (g->ultraTime != -1) {
        Font_DrawString_8008231C(D_800B27BC_ultraTimeLabel, 0x112 - (Font_StringWidth_800822C4(D_800B27BC_ultraTimeLabel) >> 1), 0x72, 2);
        Hud_DrawTime_8005F9A8(0xF6, 0x8C, g->ultraTime);
    }

    Font_DrawString_8008231C(D_800F4518_stageName, 0x36, 0x52, 1);
    g2 = &D_800EC410_game;
    Hud_DrawTime_8005F9A8(0xF6, 0x5A, g2->bestTime);

    if (g2->stage != 7 && g2->stage != 0xE) {
        Hud_DrawRankIcon_8005F6BC(0xDE, 0x52, g2->bestTime, TimeAttack_RankTimes_80097F40(g2->stage));
    }
}
