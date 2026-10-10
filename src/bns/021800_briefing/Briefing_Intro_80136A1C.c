#include "ctx.h"
#include "textcursor.h"
#include "roomgrid.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 pad0[8];
    u16 file1;                          // file id of load-list entry 1 (plus n, picked by Room_Kind: 0/2/4/6/8/0xA/0xC)
    u8 padA[6];
    u16 file2;                          // file id of load-list entry 2 (plus the same n)
} Unk8013AF04;

extern Unk8 D_8013AE30_clearRect;
extern Game D_800EC410_game;
extern TextCursor D_8013B9D8_textCursor;
extern u8 D_8013B2B0_introScriptDefault[];
extern u8 D_8013B2EC_introScriptKind2[];
extern u8 D_8013B328_introScriptKind4[];
extern u8 D_8013B364_introScriptKind5[];
extern u8 D_8013B3A0_introScriptKind7[];
extern u8 D_8013B3DC_introScriptKind10[];
extern u8 D_8013B450_introScriptPark[];
extern Unk8013AF04 D_8013AF04_introLoadList;
extern s32 D_8013AEE0_state;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void DrawSync(s32);
extern void Mem_Init_8008C0FC(void);
extern s32 Room_Kind_80010CA4(u16);
extern void Load_StartList_80011194(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern s32 Briefing_IntroUpdate_80137198(void);
extern void VSync(s32);
extern void Briefing_DrawBlackBackground_80139748(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Cd_Manage_800125B8(void);
extern void func_800965BC(u16);

// The mode-8 intro screen Briefing_Main runs before the briefing. On exit it sets this room's Room_Kind bit in
// D_800DFEB8_briefedEras (func_800965BC); LevelSelect_EntryKind_80097798 returns 0 only while that bit is clear and the
// room's level is D_800B38B0_briefingLevelByKind[kind].
s32 Briefing_Intro_80136A1C(void) {
    Unk8 rect;
    s32 n;
    s32 k;

    rect = D_8013AE30_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x1000;
    DrawSync(0);
    Mem_Init_8008C0FC();
    D_8013B9D8_textCursor.pc = (u16 *)D_8013B2B0_introScriptDefault;
    D_8013B9D8_textCursor.unk48 = 0;
    n = 0;
    switch (Room_Kind_80010CA4(D_800EC410_game.room)) {
    case 2:
        n = 2;
        D_8013B9D8_textCursor.pc = (u16 *)D_8013B2EC_introScriptKind2;
        break;
    case 4:
        n = 4;
        D_8013B9D8_textCursor.pc = (u16 *)D_8013B328_introScriptKind4;
        break;
    case 5:
        n = 6;
        D_8013B9D8_textCursor.pc = (u16 *)D_8013B364_introScriptKind5;
        break;
    case 7:
        n = 8;
        D_8013B9D8_textCursor.pc = (u16 *)D_8013B3A0_introScriptKind7;
        break;
    case 10:
        n = 0xA;
        D_8013B9D8_textCursor.pc = (u16 *)D_8013B3DC_introScriptKind10;
        break;
    case 11:
        n = 0xC;
        D_8013B9D8_textCursor.pc = (u16 *)D_8013B450_introScriptPark;
        D_8013B9D8_textCursor.unk48 = 1;
        break;
    }
    D_8013AF04_introLoadList.file1 += n;
    D_8013AF04_introLoadList.file2 += n;
    Load_StartList_80011194(&D_8013AF04_introLoadList);
    D_8013B9D8_textCursor.clut = 0x3FDF;
    D_8013B9D8_textCursor.tpage = 6;
    D_8013B9D8_textCursor.scale = 0x10;
    // DRAWENV isbg (0x18) and r0/g0/b0 (0x19-0x1B)
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.db[1].draw.r0 = 0;
    D_800EC410_game.db[0].draw.r0 = 0;
    D_800EC410_game.db[1].draw.g0 = 0;
    D_800EC410_game.db[0].draw.g0 = 0;
    D_800EC410_game.db[1].draw.b0 = 8;
    D_800EC410_game.db[0].draw.b0 = 8;
    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        if (Briefing_IntroUpdate_80137198() < 0) {
            break;
        }
        DrawSync(0);
        VSync(2);
        D_800EC410_game.frame++;
        if (D_8013AEE0_state == 1 || D_8013AEE0_state == 3) {
            k = D_8013B9D8_textCursor.wipePhase;
            if (k == 0) {
                Briefing_DrawBlackBackground_80139748();
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_8013B9D8_textCursor.wipePhase = 1;
                D_8013B9D8_textCursor.wipeBuf = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_textCursor.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_textCursor.wipeBuf ^ 1)].draw);
            } else if (k == 2) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_textCursor.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_textCursor.wipeBuf ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_8013AEE0_state = k;
            }
        } else {
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        }
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }
    func_800965BC(D_800EC410_game.room);
    return 0;
}
