#include "ctx.h"
#include "player.h"
#include "monkey.h"
#include "game.h"

typedef struct {
    u8 pad0[0xA];
    u8 unkA;
    u8 padB;
    s32 unkC;
    u8 pad10[8];
} Entry18;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u16 unk4;
    s16 unk6;
    s16 unk8[8][8];
    s16 unk88[8][8][8];
} Tbl;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[8];
    s32 unk20;
    s32 unk24;
    s16 unk28;
} Hdr;

extern s32 D_800AEC3C_monkeyTick;
extern Monkey D_800E55C0_monkeys[8];
extern void *D_800B4DB8_monkeyTarget;
extern Player D_800EC2A0_player;
extern Monkey *D_800E55B0_nearMonkeys[4];
extern s32 D_800A8B38_demoPlaying;
extern s32 D_800B4DD0_monkeyRand;
extern Hdr *D_800B4DD4_monkeyHeader;
extern u8 *D_800B4DB0_monParams;
extern Game D_800EC410_game;
extern s16 D_800AEC46_aliveMonkeys;
extern s16 D_800AEC44_initialAliveMonkeys;
extern u8 D_800B4DB4_noMonkeyData;
extern char D_800A4A10_strTooManyMonkeys[];
extern Tbl *D_800B4DCC_monkeyRoutes;
extern Entry18 *D_800B4DC0_monkeyNodes;
extern u16 D_800B4DE0_monkeyEdgeCount;
extern u8 *D_800B4DDC_monkeyEdges;
extern s16 D_800B4DD8_monkeyNodeCount;
extern s16 D_800AEC48_roomMonkeyCount;
extern Monkey *D_800B4DC8_curMonkey;

extern void Monkeys_ClearVoiceQueue_80033728(void);
extern void Mem_ZeroWords_80032728(void *, s32);
extern s32 func_80033A0C(void);
extern s32 func_8002E540(s32);
extern void func_800A3800(char *, s32);
extern void DebugMenu_SetupMonCount_80043080(void);
extern void DebugMenu_SetupMonParams_80043110(s32);
extern void Monkey_Init_8003A434(s16, s32, s32);
extern void Monkeys_RestoreStates_80033318(void);
extern void Monkeys_SelectNearest_800426E4(void);

// Room setup for monkeys: clears the 8 slots of D_800E55C0_monkeys and the near
// set, then creates the room's monkeys from the room header (D_800EC410_game+0x8248);
// too many prints "Error!!! Too many monkeys in one area. Max is %d".
void Monkeys_InitRoom_800395AC(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 base;
    Tbl *p;
    u8 *data;

    D_800AEC3C_monkeyTick = 0;
    Monkeys_ClearVoiceQueue_80033728();
    D_800B4DB8_monkeyTarget = &D_800EC2A0_player;
    for (i = 0; i < 8; i++) {
        Mem_ZeroWords_80032728(&D_800E55C0_monkeys[i], 0x94);
    }
    for (i = 0; i < 4; i++) {
        D_800E55B0_nearMonkeys[i] = 0;
    }
    if (D_800A8B38_demoPlaying != 0 || func_80033A0C() != 0) {
        D_800B4DD0_monkeyRand = 0;
    } else {
        D_800B4DD0_monkeyRand = func_8002E540(-1) * 8991;
    }
    D_800B4DD4_monkeyHeader = (Hdr *)D_800EC410_game.monkeyData;
    D_800B4DB0_monParams = (u8 *)D_800B4DD4_monkeyHeader + 0x2A;
    for (i = 0; i < 8; i++) {
        D_800E55C0_monkeys[i].state = 2;
    }
    if (D_800B4DD4_monkeyHeader->unk0 != 0x11) {
        D_800EC410_game.totalMonkeys = 0;
        D_800AEC46_aliveMonkeys = 0;
        D_800B4DB4_noMonkeyData = 1;
        return;
    }
    D_800B4DB4_noMonkeyData = 0;
    if (D_800B4DD4_monkeyHeader->unk28 >= 5) {
        func_800A3800(D_800A4A10_strTooManyMonkeys, 4);
        D_800AEC46_aliveMonkeys = 4;
    } else {
        D_800AEC46_aliveMonkeys = D_800B4DD4_monkeyHeader->unk28;
    }
    base = D_800EC410_game.monkeyData;
    D_800EC410_game.monkeyLods[0] = base + D_800B4DD4_monkeyHeader->unk8;
    D_800EC410_game.monkeyLods[1] = base + D_800B4DD4_monkeyHeader->unkC;
    D_800EC410_game.monkeyLods[2] = base + D_800B4DD4_monkeyHeader->unk10;
    D_800EC410_game.monkeyLods[3] = base + D_800B4DD4_monkeyHeader->unk14;
    D_800EC410_game.monkeyAnimA = base + D_800B4DD4_monkeyHeader->unk20;
    D_800EC410_game.monkeyAnimB = base + D_800B4DD4_monkeyHeader->unk24;
    D_800AEC44_initialAliveMonkeys = D_800AEC46_aliveMonkeys;
    p = (Tbl *)(base + D_800B4DD4_monkeyHeader->unk4);
    if (p != 0) {
        D_800B4DCC_monkeyRoutes = p;
        D_800B4DC0_monkeyNodes = (Entry18 *)((u8 *)p + 0x488);
        data = (u8 *)p + p->unk2;
        D_800B4DE0_monkeyEdgeCount = p->unk4;
        D_800B4DDC_monkeyEdges = (u8 *)p + p->unk6;
        D_800B4DD8_monkeyNodeCount = (u32)(p->unk2 - 0x488) / 24;
    }
    for (i = 0; i < 8; i++) {
        if (D_800B4DCC_monkeyRoutes->unk8[i][0] == -1) {
            break;
        }
    }
    D_800EC410_game.totalMonkeys = (n = i < 0 ? 0 : i);
    D_800AEC48_roomMonkeyCount = n;
    for (i = 0; i < 8; i++) {
        D_800E55C0_monkeys[i].state = 2;
    }
    for (i = 0; i < D_800AEC48_roomMonkeyCount; i++) {
        for (j = 0; j < 8; j++) {
            if (D_800B4DCC_monkeyRoutes->unk8[i][j] == -1) {
                break;
            }
        }
        D_800E55C0_monkeys[i].startNodeCount = j;
    }
    for (i = 0; i < D_800AEC48_roomMonkeyCount; i++) {
        for (j = 0; j < 8; j++) {
            if (D_800B4DCC_monkeyRoutes->unk88[i][j][0] == -1) {
                D_800E55C0_monkeys[i].routeLen = j;
                break;
            }
            for (k = 0; i < 8; k++) {
                if (D_800B4DCC_monkeyRoutes->unk88[i][j][k] == -1) {
                    break;
                }
            }
            D_800E55C0_monkeys[i].stepWait[j] = k;
        }
        if (j == 8) {
            D_800E55C0_monkeys[i].routeLen = j;
        }
    }
    DebugMenu_SetupMonCount_80043080();
    DebugMenu_SetupMonParams_80043110(0);
    if (D_800EC410_game.totalMonkeys > 0) {
        for (i = 0; i < D_800B4DD8_monkeyNodeCount; i++) {
            D_800B4DC0_monkeyNodes[i].unkC = (s32)data;
            data += D_800B4DC0_monkeyNodes[i].unkA * 2;
        }
        for (i = 0; i < D_800AEC48_roomMonkeyCount; i++) {
            D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
            Monkey_Init_8003A434(i, 0, 0);
        }
        Monkeys_RestoreStates_80033318();
        D_800AEC46_aliveMonkeys = D_800EC410_game.totalMonkeys > D_800AEC46_aliveMonkeys ? D_800AEC46_aliveMonkeys : D_800EC410_game.totalMonkeys;
        Monkeys_SelectNearest_800426E4();
    }
}
