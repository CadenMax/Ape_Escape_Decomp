#include "ctx.h"
#include "textcursor.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_80139B08_timeAttackText[];
extern TextCursor D_80139B70_textCursor;

extern u8 *Results_NthString_801361D8(u8 *, s32);
extern void Results_DrawText_801372CC(u8 *);
extern s16 *TimeAttack_RankTimes_80097F40(u16);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern void Hud_DrawRankIcon_8005F6BC(s32, s32, s32, s16 *);

// Time-attack block of the results screen (seen in PCSX-Redux): "Clear Time"
// (D_800EC410_game+0x8148), "Best Time" (+0x814C), "New Record." when faster, and
// "Your time ranked" Gold / Silver / Bronze from TimeAttack_RankTimes.
void Results_DrawTimeAttack_8013849C(void) {
    s16 *ptr;
    s32 val;

    val = D_800EC410_game.stageClock;
    ptr = TimeAttack_RankTimes_80097F40(D_800EC410_game.level);
    D_80139B70_textCursor.scale = 0x10;
    D_80139B70_textCursor.x = 0x20;
    D_80139B70_textCursor.y = 0x4A;
    Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 0));
    Hud_DrawTime_8005F9A8(0x40, 0x5C, val);
    D_80139B70_textCursor.x = 0x20;
    D_80139B70_textCursor.y = 0x6E;
    Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 1));
    Hud_DrawTime_8005F9A8(0x40, 0x80, D_800EC410_game.bestTime);
    if (val < (u32)D_800EC410_game.bestTime) {
        D_80139B70_textCursor.x = 0x40;
        D_80139B70_textCursor.y = 0xD0;
        Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 6));
    }
    if (ptr[0] >= val) {
        D_80139B70_textCursor.x = 0x34;
        D_80139B70_textCursor.y = 0x94;
        Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 2));
        D_80139B70_textCursor.x = 0x8C;
        D_80139B70_textCursor.y = 0xB4;
        if (ptr[2] >= val) {
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 3));
        } else if (ptr[1] >= val) {
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 4));
        } else {
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 5));
        }
        Hud_DrawRankIcon_8005F6BC(0x7C, 0xAC, val, ptr);
    }
}
