#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    void *unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 pad1E;
    void *unk20;
    u8 pad24[4];
    s16 unk28;
    s16 pad2A;
    s16 unk2C;
    u8 pad2E[0x48 - 0x2E];
    s32 unk48;
    s32 unk4C;
    u8 pad50[0x58 - 0x50];
    s32 unk58;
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
    s16 unk0;
    u8 pad2[6];
    s16 unk8;
    u8 padA[6];
    s16 unk10;
} Unk801389F4;

extern Unk8 D_801394C0_clearRect;
extern Game D_800EC410_game;
extern Unk800EC060 D_800EC060_roomGrid;
extern Ctl D_80139B70_textCursor;
extern s16 D_80139B74;
extern u8 D_801395D4_loadListRace[];
extern u8 D_801395B4_loadListAllCleared[];
extern u8 D_80139594_loadList[];
extern s16 D_80139590_state;
extern s16 D_80139592_allCleared;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_8002FB10(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Mem_Init_8008C0FC(void);
extern void func_800286EC(s32);
extern void Load_StartList_80011194(void *);
extern void Results_SelectVoiceAndRank_80138F8C(void);
extern void Results_InitTunnelMesh_80138B60(void);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 Results_Update_801368FC(void);
extern void func_8002E540(s32);
extern void Results_AddDrawStp_80137CA4(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);
extern void Cd_StopXA_8001231C(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 func_80096648(s32);

// Stage results (modes 0xC, 0x14, 0x19; module bns.01D800). Identified from
// its text ("Monkeys Captured", "Clear Time", "Best Time", "Your time ranked",
// "New Record.", "Spike wins." / "Buzz wins."). Seen in PCSX-Redux: leaving
// Raining Lake gave mode 0xC and "ALL CLEAR! Monkeys Captured" at the lab
// desk, with bns.030000 also loaded in the second slot (0x8013D000).
// Afterwards: time-attack results (0x14) go back to the level select (9),
// others to the Time Station (0xD). The first clear of level 6 or 13 goes
// instead to the Buzz Attack race briefing (0x17, rooms 0x13 / 0x24), and
// some levels start a cutscene (0x1A with scene 4 or 1).
s32 Results_Main_80136208(void) {
    Unk8 rect;
    s32 k;
    s32 j;

    rect = D_801394C0_clearRect;
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&rect, 0, 0, 0);
    func_8002FB10(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.unk24 = 0;
    D_800EC060_roomGrid.unk28 = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x1000;
    Mem_Init_8008C0FC();
    func_800286EC(0);
    D_80139B74 = 0x3FDF;
    switch (D_800EC410_game.room) {
    case 0x13:
    case 0x24:
        Load_StartList_80011194(D_801395D4_loadListRace);
        D_80139B74 = 0x1B;
        break;
    case 0xFF:
        Load_StartList_80011194(D_801395B4_loadListAllCleared);
        break;
    default:
        Load_StartList_80011194(D_80139594_loadList);
        break;
    }
    D_800EC410_game.bufIdx = 0;
    Results_SelectVoiceAndRank_80138F8C();
    D_80139590_state = 0;
    D_80139B70_textCursor.unk6 = 0x26;
    D_80139B70_textCursor.unkC = 0x20;
    D_80139B70_textCursor.unk14 = -0x1000;
    D_80139B70_textCursor.unk10 = 0;
    D_80139B70_textCursor.unk12 = 0;
    D_80139B70_textCursor.unk18 = 0;
    D_80139B70_textCursor.unk1A = 0;
    D_80139B70_textCursor.unk1C = 0;
    D_80139B70_textCursor.unk58 = 0;
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.db[1].draw.r0 = 0;
    D_800EC410_game.db[0].draw.r0 = 0;
    D_800EC410_game.db[1].draw.g0 = 0;
    D_800EC410_game.db[0].draw.g0 = 0;
    D_800EC410_game.db[1].draw.b0 = 0;
    D_800EC410_game.db[0].draw.b0 = 0;
    Results_InitTunnelMesh_80138B60();
    do {
        Pad_Update_80013254(0);
        D_800EC410_game.frame++;
        Gfx_SwapBuffers_8005DF78();
        D_80139B70_textCursor.unk8 = (u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuffer) + 0x4080;
        if (Results_Update_801368FC() < 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(2);
        switch (D_80139590_state) {
        case 1:
            k = D_80139B70_textCursor.unk28;
            if (k == 0) {
                Results_AddDrawStp_80137CA4();
                func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_80139B70_textCursor.unk28 = 1;
                D_80139B70_textCursor.unk2C = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                func_80028F1C(&D_800EC410_game.db[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
            } else if (k == 2) {
                func_80028F1C(&D_800EC410_game.db[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_80139590_state = k;
            }
            break;
        case 3:
            j = D_80139B70_textCursor.unk28;
            if (j == 0) {
                func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                D_80139B70_textCursor.unk28 = 1;
                D_80139B70_textCursor.unk2C = D_800EC410_game.bufIdx;
            } else if (j == 1) {
                func_80028F1C(&D_800EC410_game.db[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
            } else if (j == 2) {
                func_80028F1C(&D_800EC410_game.db[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
                D_80139590_state = 4;
            }
            break;
        default:
            func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            break;
        }
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    } while (D_80139590_state != 4);
    func_800286EC(0);
    func_8002E540(0);
    Cd_StopXA_8001231C();
    Sound_StopAndUnload_800870A8(1);
    if (D_80139592_allCleared != 0) {
        D_800EC410_game.room = 0xFF;
    } else if (D_800EC410_game.gameMode == 0x14) {
        D_800EC410_game.gameMode = 9;
    } else {
        D_800EC410_game.gameMode = 0xD;
        if (D_800EC410_game.room == 0xFF) {
            return 0;
        }
        switch (D_800EC410_game.level) {
        case 6:
            if (Save_RaceFlags_80096590(0x13) & 1) {
                return 0;
            }
            D_800EC410_game.room = 0x13;
            D_800EC410_game.gameMode = 0x17;
            D_800EC410_game.selEra = 2;
            D_800EC410_game.selLevel = 0;
            break;
        case 13:
            if (Save_RaceFlags_80096590(0x24) & 1) {
                return 0;
            }
            D_800EC410_game.room = 0x24;
            D_800EC410_game.gameMode = 0x17;
            D_800EC410_game.selEra = 5;
            D_800EC410_game.selLevel = 0;
            break;
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
            if (func_80096648(4)) {
                return 0;
            }
            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 4;
            break;
        case 17:
            if (func_80096648(1)) {
                return 0;
            }
            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 1;
            break;
        }
    }
    return 0;
}
