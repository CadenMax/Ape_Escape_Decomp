#include "ctx.h"

extern s32 func_80010CC0(s32);
extern void func_80096660(s32);

typedef struct Pair {
    u8 unk0;
    u8 unk1;
} Pair;

typedef struct EntryA {
    Pair unk0[4];
    u8 unk8;
} EntryA;

typedef struct EntryB {
    s16 unk0[150];
    s16 roomIds[24];
} EntryB;

extern EntryA D_801398F4[];
extern EntryB D_80138A00_eraTable[];

/* Returns a per-level status for the first badge in func_8013606C: 1 draws it
 * steadily, 2 makes it blink and also shows the flashing counter sprites at the
 * bottom left. Meaning of the values not yet known. */
void func_801383C8(s32 arg0, s32 arg1) {
    func_80096660(func_80010CC0(D_80138A00_eraTable[arg0].roomIds[D_801398F4[arg0].unk0[arg1].unk1]));
}
