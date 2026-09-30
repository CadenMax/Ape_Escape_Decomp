#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} UnkA8610;

typedef struct {
    u32 addr : 20;
    u32 flags : 12;
} DmaTag;

extern UnkA8610 D_800A8610_xaTracks[];
extern DmaTag D_800B7F10_fileTable[];
extern u8 D_800A41B0[];

extern s32 func_80026100(void *, void *);
extern s32 func_80025D84(void *);
extern s32 func_800240AC(s32, void *, s32);
extern s32 func_80027F10(s32, void *, s32);
extern void func_800280AC(s32, void *);
extern void Cd_FilePos_80012C0C(void *, u16);
extern s32 func_8002431C(s32, void *, s32);

s32 Cd_LoadFileTable_80011CF8(void) {
    u8 sp10[0x18];
    u8 sp28[8];
    u8 sp30[8];
    s32 base;
    s32 i;
    u32 next;

    while (func_80026100(sp10, D_800A41B0) == 0) {
    }
    base = func_80025D84(sp10);
    while (func_800240AC(2, sp10, 0) == 0) {
    }
    while (func_80027F10(1, D_800B7F10_fileTable, 0x80) == 0) {
    }
    func_800280AC(0, sp30);
    for (i = 0; i < 0x1C0; i++) {
        next = D_800B7F10_fileTable[i].addr + 1;
        D_800B7F10_fileTable[i].addr = next + base;
    }
    Cd_FilePos_80012C0C(sp10, 0x1C5);
    base = func_80025D84(sp10);
    for (i = 4; i < 0x10; i++) {
        D_800A8610_xaTracks[i].unk0 = base;
    }
    Cd_FilePos_80012C0C(sp10, 0x1C4);
    base = func_80025D84(sp10);
    for (i = 0x10; i < 0x18; i++) {
        D_800A8610_xaTracks[i].unk0 = base;
    }
    Cd_FilePos_80012C0C(sp10, 0x1C1);
    base = func_80025D84(sp10);
    for (i = 0x18; i < 0x1F; i++) {
        D_800A8610_xaTracks[i].unk0 = base;
    }
    Cd_FilePos_80012C0C(sp10, 0x1C0);
    base = func_80025D84(sp10);
    for (i = 0x1F; i < 0x2B; i++) {
        D_800A8610_xaTracks[i].unk0 = base;
    }
    Cd_FilePos_80012C0C(sp10, 0x1C2);
    base = func_80025D84(sp10);
    for (i = 0x2B; i < 0x33; i++) {
        D_800A8610_xaTracks[i].unk0 = base;
    }
    Cd_FilePos_80012C0C(sp10, 0x1C3);
    base = func_80025D84(sp10);
    for (i = 0x33; i < 0x3A; i++) {
        D_800A8610_xaTracks[i].unk0 = base;
    }
    sp28[0] = 0xC8;
    while (func_8002431C(0xE, sp28, 0) == 0) {
    }
    while (func_8002431C(0xC, 0, 0) == 0) {
    }
    return 0;
}
