#include "ctx.h"
#include "game.h"

typedef struct {
    u8 unk0[8];
} Buf8;

extern Game D_800EC410_game;
extern Buf8 D_8013AE30_clearRect;
extern s32 D_8013AEE0_state;
extern s32 D_8013BA20_scriptCtlExtraModel;
extern s8 D_8013B48C_stageNameIndex[];
extern u8 D_8013AF50_stageNames[];
extern u8 D_800F4518_stageName[];

extern void Briefing_Intro_80136A1C(void);
extern s32 Save_ProgressByte_8009648C(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern void Briefing_Screen_801375B4(void);
extern s32 Room_Stage_80010CC0(s32);
extern u8 *Briefing_NthString_801361D8(u8 *, s32);
extern void Stage_GetInfo_80097DEC(s32, void *);
extern void VSync(s32);

// Stage briefing before a stage (modes 8, 0xA, 0x12, 0x17; module bns.021800).
// Seen in PCSX-Redux: 0xA "This stage has been COMPLETED" with monkeys and coin
// counts, 0x12 "TIME ATTACK! Capture N monkeys, Beat the best time", and mode 8
// after the NEW GAME intro (room 1). Mode 8 (first visit) first runs
// Briefing_Intro_80136A1C, then carries on as 0xA. Next mode: 0x12 -> 0x13 (time attack
// play), 0x17 -> 0x18 (Buzz Attack race), otherwise 0xB (normal play).
s32 Briefing_Main_8013683C(void) {
    Buf8 rect;
    s32 id;
    s8 c;
    u8 *src;
    u8 *dst;

    rect = D_8013AE30_clearRect;
    D_8013AEE0_state = 0;

    if (D_800EC410_game.gameMode == 8) {
        Briefing_Intro_80136A1C(); // first visit only: an extra screen before the briefing
        D_800EC410_game.gameMode = 0xA;
        D_8013AEE0_state = 0;
        D_8013BA20_scriptCtlExtraModel = 0;
    }

    if (D_800EC410_game.room == 6) {
        if (Save_ProgressByte_8009648C(0xB) != 5) {
            ClearImage(&rect, 0, 0, 0);
            DrawSync(0);
            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 7;
            return 0;
        }
    }

    Briefing_Screen_801375B4();

    if (D_800EC410_game.gameMode == 0x12) {
        D_800EC410_game.gameMode = 0x13;
    } else if (D_800EC410_game.gameMode == 0x17) {
        D_800EC410_game.gameMode = 0x18;
    } else {
        D_800EC410_game.gameMode = 0xB;
    }

    // copy the stage name into D_800EC410_game+0x8108 (the level select writes its
    // chosen level's name there too)
    id = Room_Stage_80010CC0(D_800EC410_game.room);
    c = D_8013B48C_stageNameIndex[id];
    if (c != -1) {
        src = Briefing_NthString_801361D8(D_8013AF50_stageNames, c);
        dst = D_800F4518_stageName;

        while (*src != 0) {
            *dst++ = *src++;
        }

        *dst = 0;
    }

    Stage_GetInfo_80097DEC(id, (void *)0x1F800000);
    D_800EC410_game.bestTime = *(s32 *)0x1F800000;
    DrawSync(0);
    VSync(0);
    return 0;
}
