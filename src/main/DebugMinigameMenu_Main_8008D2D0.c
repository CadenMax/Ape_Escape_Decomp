#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 pad0[0x18];
    u8 isbg;
    u8 pad19[0x5C - 0x19];
    u8 disp[0x14];
    u32 ot[0x1000];
    u8 pad[8];
} DB;

typedef struct {
    s32 unk0;
    u8 *prim;
    u32 *ot;
    s32 idx;
    DB buf[2];
    u8 pad[0x8128 - 0x10 - 2 * 0x4078];
    s16 unk8128;
    u8 pad812A[4];
    u16 unk812E;
    u8 pad8130[0x34];
    u16 unk8164;
} Gfx;

typedef struct {
    u8 pad[0xC];
    s32 unkC;
    s32 unk10;
} Unk800B36E0;

extern Gfx D_800EC410;
extern Rect D_800A6544;
extern Unk800B36E0 D_800B36E0;
extern s32 D_800B3694_debugSceneNames[];
extern s32 D_800B36C0_debugDemoNames[];
extern s32 D_800B36D8;
extern s32 D_800B36DC;
extern s32 D_800B3690;

extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(Rect *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern void func_8008C470(void);
extern s32 DebugMinigameMenu_Update_8008D5EC(void);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Minigame_Run_80011A2C(s32);
extern void Cd_ReadFile_800112E4(s32, s32);
extern void func_8001256C(s32);
extern void func_80136074(s32);
extern void GalaxyMonkey_Main_80137694(void);
extern void func_80010B50(u16, u16);
extern void Load_StartTable_80011104(s32, u16);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

/* Game mode 6, a debug "MINI GAME" menu (only reachable from the title's dead
 * debug exit -4). Rows SKI / BOXING run Minigame_Run; Select leaves (999).
 * Result 3 plays cutscene D_800B3694_debugSceneNames[D_800B36D8] and result 4
 * attract demo D_800B36DC, but those rows are unreachable: the cursor wraps at 2. */
s32 DebugMinigameMenu_Main_8008D2D0(void) {
    Rect sp10;
    u8 unused[8];
    s32 r;
    s32 v;

    sp10 = D_800A6544;
    func_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    D_800EC410.buf[1].isbg = 1;
    D_800EC410.buf[0].isbg = 1;
    D_800EC410.idx = 0;
    D_800B36E0.unkC = D_800B3694_debugSceneNames[D_800B36D8];
    D_800B36E0.unk10 = D_800B36C0_debugDemoNames[D_800B36DC];
    D_800B3690 = 0;
    for (;;) {
        func_80013254(0);
        func_8005DF78();
        func_8008C470();
        r = DebugMinigameMenu_Update_8008D5EC();
        if (r >= 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(0);
        D_800EC410.unk0++;
        func_80028F1C(D_800EC410.buf[D_800EC410.idx].disp);
        func_80028D50(&D_800EC410.buf[D_800EC410.idx]);
        func_80028CE0(&D_800EC410.buf[D_800EC410.idx].ot[0xFFF]);
    }
    if (r != 999) {
      if (r < 2) {
        Minigame_Run_80011A2C(r);
      } else {
        switch (r) {
        case 3:
            Cd_ReadFile_800112E4(0x180, 0x80136000);
            func_8001256C(0);
            func_80136074(D_800B36D8);
            D_800EC410.unk8128 = r;
            break;
        case 2:
            Cd_ReadFile_800112E4(0x1AB, 0x80136000);
            func_8001256C(0);
            GalaxyMonkey_Main_80137694();
            D_800EC410.unk8128 = 3;
            break;
        case 4:
            D_800EC410.unk812E = (v = *(u16 *)&D_800B36DC) + 0x63;
            { s32 a = D_800EC410.unk812E;
            do { D_800EC410.unk8128 = 0x24; } while (0);
            D_800EC410.unk8164 = v;
            func_80010B50(a, v); }
            Load_StartTable_80011104(1, D_800EC410.unk812E);
            for (;;) {
                r = Load_Poll_800116C0();
                if (r != 0) {
                    break;
                }
                Cd_Manage_800125B8();
                func_8002E540(2);
            }
            break;
        }
      }
    } else {
        D_800EC410.unk8128 = 3;
    }
    return 0;
}
