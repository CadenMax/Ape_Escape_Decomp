#include "ctx.h"
#include "game.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 monkeysCaught;                  // monkeys caught in the level
    u16 monkeysToCatch;                 // monkeys required to clear (level table byte 2)
    u16 stageMonkeys;                   // monkeys in the level (Stage_MonkeyCount)
    u16 monkeysToCatchTimeAttack;       // Time Attack monkeys to catch (level table byte 4)
    u16 padC[2];
    u16 clearStatus;                    // CLEAR_STATUS_* of the level
    u16 pad12;
    u8 stage18[0x10];                   // second Stage_GetInfo_80097DEC record, filled for level 0x18 (first Specter Land level) on the CLEARED path
    u16 stage18Status;                  // clear status of level 0x18 (the +0x14 record's +0x10)
} Scratch;

extern Game D_800EC410_game;
extern u8 D_8013B608_linesRaceRule[];
extern u8 D_8013B5D2_linesCatchSpecter[];
extern u8 D_8013B58A_linesRemaining[];
extern u8 D_8013B578_linesCapture[];
extern u8 D_8013B5AE_linesCaptureMore[];
extern u8 D_8013B59C_linesCleared[];
extern u8 D_8013B5C0_linesCompleted[];
extern u8 D_8013B4CC_messages[];
extern s16 D_8013B82A_model1Flags;

extern void Briefing_DrawLines_8013912C(u8 *, s32);
extern s32 Room_Stage_80010CC0(s32);
extern void Stage_GetInfo_80097DEC(s32, void *);
extern void Briefing_DrawBigNumber_8013982C(s32, s32, s32);
extern void Briefing_DrawCounts_80138E04(void);
extern s32 TimeAttack_RankTimes_80097F40(s32);
extern s32 Briefing_NthString_801361D8(u8 *, s32);
extern s32 Font_StringWidth_800822C4(s32);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern void Hud_DrawRankIcon_8005F6BC(s32, s32, s32, s32);
void Briefing_DrawStageInfo_80139248(void) {
    Scratch *sc;
    s32 lvl;
    s32 v;
    s32 r;
    s32 g;
    s32 x;
    u8 *q;
    u16 m;

    m = D_800EC410_game.room;
    if (m == 0x13 || m == 0x24) {
        Briefing_DrawLines_8013912C(D_8013B608_linesRaceRule, 3);
        return;
    }

    sc = (Scratch *)0x1F800000;
    lvl = Room_Stage_80010CC0(m);
    Stage_GetInfo_80097DEC(lvl, sc);

    switch (D_800EC410_game.gameMode) {
    case 0xA:
        switch ((s16)sc->clearStatus) {
        case 0:
            if (lvl == 0x11 || (u32)(lvl - 0x16) < 9) {
                Briefing_DrawLines_8013912C(D_8013B5D2_linesCatchSpecter, 2);
            } else if ((s16)sc->monkeysCaught > 0) {
                v = (s16)sc->monkeysToCatch - (s16)sc->monkeysCaught;
                Briefing_DrawLines_8013912C(D_8013B58A_linesRemaining, 3);
                Briefing_DrawBigNumber_8013982C(0x30, 0x58, v);
            } else {
                v = (s16)sc->monkeysToCatch;
                Briefing_DrawLines_8013912C(D_8013B578_linesCapture, 3);
                Briefing_DrawBigNumber_8013982C(0x80, 0x58, v);
            }
            break;
        case 1:
            Stage_GetInfo_80097DEC(0x18, sc->stage18);

            if ((s16)sc->stage18Status > 0) {
                v = (s16)sc->stageMonkeys - (s16)sc->monkeysCaught;
                Briefing_DrawLines_8013912C(D_8013B5AE_linesCaptureMore, 3);
                Briefing_DrawBigNumber_8013982C(0x90, 0x58, v);
            } else {
                Briefing_DrawLines_8013912C(D_8013B59C_linesCleared, 2);
                D_8013B82A_model1Flags = 0;
            }
            break;
        case 2:
            Briefing_DrawLines_8013912C(D_8013B5C0_linesCompleted, 2);
            D_8013B82A_model1Flags = 0;
            break;
        }

        Briefing_DrawCounts_80138E04();
        break;
    case 0x14:
        break;
    case 0x12:
        v = (s16)sc->monkeysToCatchTimeAttack;
        Briefing_DrawLines_8013912C(D_8013B578_linesCapture, 3);
        Briefing_DrawBigNumber_8013982C(0x80, 0x58, v);
        r = TimeAttack_RankTimes_80097F40(lvl);
        g = D_800EC410_game.nextRankTime;
        if (g != -1) {
            q = D_8013B578_linesCapture + 0x7E;
            Briefing_DrawLines_8013912C(q, 1);
            x = Font_StringWidth_800822C4(Briefing_NthString_801361D8(D_8013B4CC_messages, *(s16 *)(D_8013B578_linesCapture + 0x7E)));
            Hud_DrawTime_8005F9A8(((s16 *)q)[1] + x + 0x18, 0xC0, g);
            Hud_DrawRankIcon_8005F6BC(((s16 *)q)[1] + x, 0xB8, g, r);
        }
        break;
    }
}
