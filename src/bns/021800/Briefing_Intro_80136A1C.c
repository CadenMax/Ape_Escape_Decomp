#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x10];
    void *unk20;
    u8 pad24[4];
    s16 unk28;
    s16 pad2A;
    s16 unk2C;
    u8 pad2E[0x48 - 0x2E];
    s32 unk48;
} Ctl;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC060;

typedef struct {
    u8 pad0[8];
    u16 unk8;
    u8 padA[6];
    u16 unk10;
} Unk8013AF04;

extern Unk8 D_8013AE30_clearRect;
extern Game D_800EC410_game;
extern Unk800EC060 D_800EC060_roomGrid;
extern Ctl D_8013B9D8_textCursor;
extern u8 D_8013B2B0_introScriptDefault[];
extern u8 D_8013B2EC_introScriptJungle[];
extern u8 D_8013B328_introScriptKind4[];
extern u8 D_8013B364_introScriptKind5[];
extern u8 D_8013B3A0_introScriptKind7[];
extern u8 D_8013B3DC_introScriptCity[];
extern u8 D_8013B450_introScriptPark[];
extern Unk8013AF04 D_8013AF04_introLoadList;
extern s32 D_8013AEE0_state;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_8002FB10(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void func_800286EC(s32);
extern void Mem_Init_8008C0FC(void);
extern s32 Room_Kind_80010CA4(u16);
extern void Load_StartList_80011194(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern s32 Briefing_IntroUpdate_80137198(void);
extern void func_8002E540(s32);
extern void Briefing_DrawBlackBackground_80139748(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);
extern void func_800965BC(u16);

// Era intro, shown once per era (Room_Kind bit in D_800DFEB8_briefedEras) before the first briefing.
s32 Briefing_Intro_80136A1C(void) {
    Unk8 rect;
    s32 n;
    s32 k;

    rect = D_8013AE30_clearRect;
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&rect, 0, 0, 0);
    func_8002FB10(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.unk24 = 0;
    D_800EC060_roomGrid.unk28 = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x1000;
    func_800286EC(0);
    Mem_Init_8008C0FC();
    D_8013B9D8_textCursor.unk20 = D_8013B2B0_introScriptDefault;
    D_8013B9D8_textCursor.unk48 = 0;
    n = 0;
    switch (Room_Kind_80010CA4(D_800EC410_game.room)) {
    case 2:
        n = 2;
        D_8013B9D8_textCursor.unk20 = D_8013B2EC_introScriptJungle;
        break;
    case 4:
        n = 4;
        D_8013B9D8_textCursor.unk20 = D_8013B328_introScriptKind4;
        break;
    case 5:
        n = 6;
        D_8013B9D8_textCursor.unk20 = D_8013B364_introScriptKind5;
        break;
    case 7:
        n = 8;
        D_8013B9D8_textCursor.unk20 = D_8013B3A0_introScriptKind7;
        break;
    case 10:
        n = 0xA;
        D_8013B9D8_textCursor.unk20 = D_8013B3DC_introScriptCity;
        break;
    case 11:
        n = 0xC;
        D_8013B9D8_textCursor.unk20 = D_8013B450_introScriptPark;
        D_8013B9D8_textCursor.unk48 = 1;
        break;
    }
    D_8013AF04_introLoadList.unk8 += n;
    D_8013AF04_introLoadList.unk10 += n;
    Load_StartList_80011194(&D_8013AF04_introLoadList);
    D_8013B9D8_textCursor.unk4 = 0x3FDF;
    D_8013B9D8_textCursor.unk6 = 6;
    D_8013B9D8_textCursor.unkC = 0x10;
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
        func_800286EC(0);
        func_8002E540(2);
        D_800EC410_game.frame++;
        if (D_8013AEE0_state == 1 || D_8013AEE0_state == 3) {
            k = D_8013B9D8_textCursor.unk28;
            if (k == 0) {
                Briefing_DrawBlackBackground_80139748();
                func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_8013B9D8_textCursor.unk28 = 1;
                D_8013B9D8_textCursor.unk2C = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                func_80028F1C(&D_800EC410_game.db[D_8013B9D8_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_8013B9D8_textCursor.unk2C ^ 1)].draw);
            } else if (k == 2) {
                func_80028F1C(&D_800EC410_game.db[D_8013B9D8_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_8013B9D8_textCursor.unk2C ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_8013AEE0_state = k;
            }
        } else {
            func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        }
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }
    func_800965BC(D_800EC410_game.room);
    return 0;
}
