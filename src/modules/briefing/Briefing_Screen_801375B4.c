#include "ctx.h"
#include "scriptctl.h"
#include "roomgrid.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 pad0[0x18];
    u8 isbg;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 pad1C[0x5C - 0x1C];
} DrawEnv;

typedef struct {
    DrawEnv draw;
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} DrawBuf;

typedef struct {
    s16 file0;                          // file id of load-list entry 0
    u8 pad2[0xE];
    s16 file2;                          // file id of load-list entry 2
} Unk8013AEE4;

typedef struct {
    s16 bronzeTime;                     // rank time [0] (Bronze)
    s16 silverTime;                     // rank time [1] (Silver)
    s16 goldTime;                       // rank time [2] (Gold)
    s16 ultraTime;                      // fourth time, the 'Ultra time'
} Range;

extern Unk8 D_8013AE30_clearRect;
extern Game D_800EC410_game;
extern ScriptCtl D_8013B9D8_scriptCtl;
extern u8 D_8013B090_script[];
extern u8 D_8013B1D0_scriptRace[];
extern u8 D_8013B130_scriptNotCleared[];
extern Unk8013AEE4 D_8013AEE4_screenLoadList;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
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
extern s32 Briefing_ScreenUpdate_80137C88(void);
extern void Briefing_InitSwirlMesh_8013A82C(void);
extern s32 Room_Stage_80010CC0(u16);
extern s32 Save_StageStatus_80096660(s32);
extern Range *TimeAttack_RankTimes_80097F40(s32);
extern Range *Stage_GetInfo_80097DEC(s32, void *);
extern void Player_SetEyeTexture_80067C68(s32);
extern void VSync(s32);
extern void Briefing_DrawBlackBackground_80139748(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Cd_Manage_800125B8(void);
extern void func_800965BC(u16);

// The briefing screen loop (Natalie in the running game: 2026-10-08-ingame-tests-round1/q4-verdicts.tsv). Runs for every briefing
// mode; PCSX-Redux showed "This stage has been COMPLETED" with monkey and coin
// counts (mode 0xA), "TIME ATTACK! Capture N monkeys, Beat the best time"
// (0x12) and "-RULE- First to goal wins." (race). Per-frame work is
// Briefing_ScreenUpdate_80137C88.
s32 Briefing_Screen_801375B4(void) {
    Unk8 rect;
    s32 k;
    s32 j;
    void *ptr;
    s32 a;
    Range *r;
    s32 v;

    rect = D_8013AE30_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.modelFarZ = 0x1000;
    DrawSync(0);
    Mem_Init_8008C0FC();
    Briefing_InitSwirlMesh_8013A82C();

    switch (D_800EC410_game.room) {
    case 0x13:
    case 0x24:
        D_8013AEE4_screenLoadList.file0 = 0x1B;
        D_8013AEE4_screenLoadList.file2 = 0x26;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B1D0_scriptRace;
        break;
    case 0x2D:
    case 0x3F:
    case 0x45:
    case 0x57:
        if (D_800EC410_game.gameMode == 0x12 || Save_StageStatus_80096660(Room_Stage_80010CC0(D_800EC410_game.room)) > 0) {
            D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B090_script;
        } else {
            D_8013AEE4_screenLoadList.file2 = 0x27;
            D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B130_scriptNotCleared;
        }
        break;
    default:
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B090_script;
        break;
    }

    Load_StartList_80011194(&D_8013AEE4_screenLoadList);
    D_800EC410_game.bufIdx = 0;
    D_8013B9D8_scriptCtl.clut = 0x1B;
    D_8013B9D8_scriptCtl.tpage = 0x26;
    D_8013B9D8_scriptCtl.scale = 0x10;
    D_8013B9D8_scriptCtl.counterFlags = 0;
    // DRAWENV isbg (0x18) and r0/g0/b0 (0x19-0x1B)
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.db[1].draw.r0 = 0;
    D_800EC410_game.db[0].draw.r0 = 0;
    D_800EC410_game.db[1].draw.g0 = 0;
    D_800EC410_game.db[0].draw.g0 = 0;
    D_800EC410_game.db[1].draw.b0 = 8;
    D_800EC410_game.db[0].draw.b0 = 8;
    D_800EC410_game.ultraTime = -1;

    if (D_800EC410_game.gameMode == 0x12) {
        a = Room_Stage_80010CC0(D_800EC410_game.room);
        r = TimeAttack_RankTimes_80097F40(a);
        Stage_GetInfo_80097DEC(a, (void *)0x1F800000);
        D_800EC410_game.nextRankTime = r->bronzeTime;
        v = *(s32 *)0x1F800000;
        if (v != -1) {
            if (r->goldTime >= v) {
                D_800EC410_game.nextRankTime = -1;
                D_800EC410_game.ultraTime = r->ultraTime;
            } else if (r->silverTime >= v) {
                D_800EC410_game.nextRankTime = r->goldTime;
            } else if (r->bronzeTime >= v) {
                D_800EC410_game.nextRankTime = r->silverTime;
            }
        }
    } else {
        D_800EC410_game.nextRankTime = -1;
    }
    while (1) {
        Pad_Update_80013254(0);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        Gfx_SwapBuffers_8005DF78();
        D_8013B9D8_scriptCtl.ot = (u32 *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuf) + 0x4080);
        D_800EC410_game.frame++;
        DebugText_Reset_8008C470();
        Player_SetEyeTexture_80067C68(0);

        if (Briefing_ScreenUpdate_80137C88() < 0) {
            break;
        }

        DrawSync(0);
        VSync(2);

        switch (D_8013AEE0_state) {
        case 1:
            k = D_8013B9D8_scriptCtl.wipePhase;
            if (k == 0) {
                Briefing_DrawBlackBackground_80139748();
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_8013B9D8_scriptCtl.wipePhase = 1;
                D_8013B9D8_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (k == 2) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_8013AEE0_state = k;
            }
            break;
        case 3:
            j = D_8013B9D8_scriptCtl.wipePhase;
            if (j == 0) {
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                D_8013B9D8_scriptCtl.wipePhase = 1;
                D_8013B9D8_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (j == 1) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (j == 2) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
            }
            break;
        default:
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            break;
        }

        DrawOTag(&((DrawBuf *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuf)))->ot[0xFFF + 4]);
        DrawOTag((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuf) + 0x4080);
        Cd_Manage_800125B8();
    }

    DrawSync(0);
    VSync(0);
    return 0;
}
