#include "ctx.h"

typedef struct {
    u8 pad0[0x7A];
    u8 unk7A;
    u8 pad7B[0xD6 - 0x7B];
    u8 unkD6;
    u8 unkD7;
    u8 padD8[2];
    u8 unkDA[8];
    u8 padE2[0x250 - 0xE2];
} Monkey;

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

typedef struct {
    u8 pad0[0x818C];
    s16 unk818C;
    u8 pad818E[0x81AC - 0x818E];
    s32 unk81AC;
    s32 unk81B0;
    s32 unk81B4;
    s32 unk81B8;
    s32 unk81BC;
    s32 unk81C0;
    u8 pad81C4[0x8248 - 0x81C4];
    s32 unk8248;
} Gfx;

extern s32 D_800AEC3C;
extern Monkey D_800E55C0_monkeys[8];
extern void *D_800B4DB8;
extern u8 D_800EC2A0_player[];
extern s32 D_800E55B0_nearMonkeys[4];
extern s32 D_800A8B38_demoPlaying;
extern s32 D_800B4DD0;
extern Hdr *D_800B4DD4;
extern u8 *D_800B4DB0;
extern Gfx D_800EC410;
extern s16 D_800AEC46_aliveMonkeys;
extern s16 D_800AEC44;
extern u8 D_800B4DB4;
extern char D_800A4A10[];
extern Tbl *D_800B4DCC;
extern Entry18 *D_800B4DC0;
extern u16 D_800B4DE0;
extern u8 *D_800B4DDC;
extern s16 D_800B4DD8;
extern s16 D_800AEC48;
extern Monkey *D_800B4DC8_curMonkey;

extern void func_80033728(void);
extern void func_80032728(void *, s32);
extern s32 func_80033A0C(void);
extern s32 func_8002E540(s32);
extern void func_800A3800(char *, s32);
extern void func_80043080(void);
extern void func_80043110(s32);
extern void func_8003A434(s16, s32, s32);
extern void func_80033318(void);
extern void Monkeys_SelectNearest_800426E4(void);

// Room setup for monkeys: clears the 8 slots of D_800E55C0_monkeys and the near
// set, then creates the room's monkeys from the room header (D_800EC410+0x8248);
// too many prints "Error!!! Too many monkeys in one area. Max is %d".
void Monkeys_InitRoom_800395AC(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 base;
    Tbl *p;
    u8 *data;

    D_800AEC3C = 0;
    func_80033728();
    D_800B4DB8 = D_800EC2A0_player;
    for (i = 0; i < 8; i++) {
        func_80032728(&D_800E55C0_monkeys[i], 0x94);
    }
    for (i = 0; i < 4; i++) {
        D_800E55B0_nearMonkeys[i] = 0;
    }
    if (D_800A8B38_demoPlaying != 0 || func_80033A0C() != 0) {
        D_800B4DD0 = 0;
    } else {
        D_800B4DD0 = func_8002E540(-1) * 8991;
    }
    D_800B4DD4 = (Hdr *)D_800EC410.unk8248;
    D_800B4DB0 = (u8 *)D_800B4DD4 + 0x2A;
    for (i = 0; i < 8; i++) {
        D_800E55C0_monkeys[i].unk7A = 2;
    }
    if (D_800B4DD4->unk0 != 0x11) {
        D_800EC410.unk818C = 0;
        D_800AEC46_aliveMonkeys = 0;
        D_800B4DB4 = 1;
        return;
    }
    D_800B4DB4 = 0;
    if (D_800B4DD4->unk28 >= 5) {
        func_800A3800(D_800A4A10, 4);
        D_800AEC46_aliveMonkeys = 4;
    } else {
        D_800AEC46_aliveMonkeys = D_800B4DD4->unk28;
    }
    base = D_800EC410.unk8248;
    D_800EC410.unk81AC = base + D_800B4DD4->unk8;
    D_800EC410.unk81B0 = base + D_800B4DD4->unkC;
    D_800EC410.unk81B4 = base + D_800B4DD4->unk10;
    D_800EC410.unk81B8 = base + D_800B4DD4->unk14;
    D_800EC410.unk81BC = base + D_800B4DD4->unk20;
    D_800EC410.unk81C0 = base + D_800B4DD4->unk24;
    D_800AEC44 = D_800AEC46_aliveMonkeys;
    p = (Tbl *)(base + D_800B4DD4->unk4);
    if (p != 0) {
        D_800B4DCC = p;
        D_800B4DC0 = (Entry18 *)((u8 *)p + 0x488);
        data = (u8 *)p + p->unk2;
        D_800B4DE0 = p->unk4;
        D_800B4DDC = (u8 *)p + p->unk6;
        D_800B4DD8 = (u32)(p->unk2 - 0x488) / 24;
    }
    for (i = 0; i < 8; i++) {
        if (D_800B4DCC->unk8[i][0] == -1) {
            break;
        }
    }
    D_800EC410.unk818C = (n = i < 0 ? 0 : i);
    D_800AEC48 = n;
    for (i = 0; i < 8; i++) {
        D_800E55C0_monkeys[i].unk7A = 2;
    }
    for (i = 0; i < D_800AEC48; i++) {
        for (j = 0; j < 8; j++) {
            if (D_800B4DCC->unk8[i][j] == -1) {
                break;
            }
        }
        D_800E55C0_monkeys[i].unkD6 = j;
    }
    for (i = 0; i < D_800AEC48; i++) {
        for (j = 0; j < 8; j++) {
            if (D_800B4DCC->unk88[i][j][0] == -1) {
                D_800E55C0_monkeys[i].unkD7 = j;
                break;
            }
            for (k = 0; i < 8; k++) {
                if (D_800B4DCC->unk88[i][j][k] == -1) {
                    break;
                }
            }
            D_800E55C0_monkeys[i].unkDA[j] = k;
        }
        if (j == 8) {
            D_800E55C0_monkeys[i].unkD7 = j;
        }
    }
    func_80043080();
    func_80043110(0);
    if (D_800EC410.unk818C > 0) {
        for (i = 0; i < D_800B4DD8; i++) {
            D_800B4DC0[i].unkC = (s32)data;
            data += D_800B4DC0[i].unkA * 2;
        }
        for (i = 0; i < D_800AEC48; i++) {
            D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
            func_8003A434(i, 0, 0);
        }
        func_80033318();
        D_800AEC46_aliveMonkeys = D_800EC410.unk818C > D_800AEC46_aliveMonkeys ? D_800AEC46_aliveMonkeys : D_800EC410.unk818C;
        Monkeys_SelectNearest_800426E4();
    }
}
