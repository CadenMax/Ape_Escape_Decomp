#include "ctx.h"

typedef struct TimeEntry {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0x2];
} TimeEntry;

typedef struct Pair {
    u8 unk0;
    u8 unk1;
} Pair;

typedef struct Save {
    u8 pad0[0x28];
    u8 unk28[0x19];
    u8 pad41[0x5];
    u8 unk46;
    u8 pad47;
    u8 unk48[0x20];
    Pair unk68[0x80];
    u8 pad168[0x668 - 0x168];
    u32 unk668;
    u8 pad66C[0x4];
    u32 unk670;
    u8 unk674;
    u8 pad675[0x690 - 0x675];
    u32 unk690[0x19];
} Save;

extern s32 Save_TotalMonkeysCaught_80096390(u8 *);

s32 Save_CompletionScore_8009824C(Save *save) {
    s32 score;
    s32 i;
    Pair *p;

    score = Save_TotalMonkeysCaught_80096390(save->unk48);
    for (i = 0; i < 25; i++) {
        if (i != 0 && i != 7 && i != 14 && i != 18 && i != 19 && i != 23) {
            if (save->unk28[i] == 1) {
                score += 15;
            } else if (save->unk28[i] == 2) {
                score += 25;
            }
            if (save->unk690[i] < ((TimeEntry *) 0x80102400)[i].unkC) {
                score += 8;
            } else if (save->unk690[i] < ((TimeEntry *) 0x80102400)[i].unkA) {
                score += 7;
            } else if (save->unk690[i] < ((TimeEntry *) 0x80102400)[i].unk8) {
                score += 5;
            }
        }
    }
    if (save->unk46 == 2) {
        score += 15;
    }
    if (save->unk668 & 0x10) {
        score += 15;
    }
    if (save->unk668 & 0x1000) {
        score += 15;
    }
    p = save->unk68;
    for (i = 0; i < 0x80; i++) {
        if (p[i].unk0 == 0xFF) {
            break;
        }
        score += 2;
    }
    if ((save->unk670 & 0xFF) == 5) {
        score += 8;
    }
    if (((save->unk670 >> 8) & 0xFF) == 5) {
        score += 8;
    }
    if (save->unk674 == 5) {
        score += 8;
    }
    return score;
}
