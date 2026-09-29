#include "ctx.h"

typedef struct {
    u8 unk0[0x8128];
    u16 unk8128;
    u8 unk812A[4];
    u16 unk812E;
    u8 unk8130[0x1C];
    s32 unk814C;
    u8 unk8150[0x12];
    s16 unk8162;
} GameState;

typedef struct {
    u8 unk0[8];
} Buf8;

extern GameState D_800EC410;
extern Buf8 D_8013AE30;
extern s32 D_8013AEE0;
extern s32 D_8013BA20;
extern s8 D_8013B48C_levelNameIndex[];
extern u8 D_8013AF50_levelNames[];
extern u8 D_800F4518[];

extern void func_80136A1C(void);
extern s32 Save_ProgressByte_8009648C(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Briefing_Screen_801375B4(void);
extern s32 Room_Level_80010CC0(s32);
extern u8 *Briefing_NthString_801361D8(u8 *, s32);
extern void func_80097DEC(s32, void *);
extern void func_8002E540(s32);

// Stage briefing before a stage (modes 8, 0xA, 0x12, 0x17; module bns.021800).
// Seen in PCSX-Redux: 0xA "This stage has been COMPLETED" with monkeys and coin
// counts, 0x12 "TIME ATTACK! Capture N monkeys, Beat the best time", and mode 8
// after the NEW GAME intro (room 1). Mode 8 (first visit) first runs
// func_80136A1C, then carries on as 0xA. Next mode: 0x12 -> 0x13 (time attack
// play), 0x17 -> 0x18 (Buzz Attack race), otherwise 0xB (normal play).
s32 Briefing_Main_8013683C(void) {
    Buf8 sp10;
    s32 id;
    s8 c;
    u8 *src;
    u8 *dst;

    sp10 = D_8013AE30;
    D_8013AEE0 = 0;
    if (D_800EC410.unk8128 == 8) {
        func_80136A1C(); // first visit only: an extra screen before the briefing
        D_800EC410.unk8128 = 0xA;
        D_8013AEE0 = 0;
        D_8013BA20 = 0;
    }
    if (D_800EC410.unk812E == 6) {
        if (Save_ProgressByte_8009648C(0xB) != 5) {
            func_80028870(&sp10, 0, 0, 0);
            func_800286EC(0);
            D_800EC410.unk8128 = 0x1A;
            D_800EC410.unk8162 = 7;
            return 0;
        }
    }
    Briefing_Screen_801375B4();
    if (D_800EC410.unk8128 == 0x12) {
        D_800EC410.unk8128 = 0x13;
    } else if (D_800EC410.unk8128 == 0x17) {
        D_800EC410.unk8128 = 0x18;
    } else {
        D_800EC410.unk8128 = 0xB;
    }
    // copy the stage name into D_800EC410+0x8108 (the level select writes its
    // chosen level's name there too)
    id = Room_Level_80010CC0(D_800EC410.unk812E);
    c = D_8013B48C_levelNameIndex[id];
    if (c != -1) {
        src = Briefing_NthString_801361D8(D_8013AF50_levelNames, c);
        dst = D_800F4518;
        while (*src != 0) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
    func_80097DEC(id, (void *)0x1F800000);
    D_800EC410.unk814C = *(s32 *)0x1F800000;
    func_800286EC(0);
    func_8002E540(0);
    return 0;
}
