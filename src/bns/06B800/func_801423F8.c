#include "ctx.h"

typedef struct Entry38 {
    char pad0[2];
    s16 unk2;
    s16 unk4;
    char pad6[2];
    s16 unk8;
    char padA[4];
    s16 unkE;
    char pad10[8];
    u16 unk18;
    char pad1A[0x1E];
} Entry38;

typedef struct Obj20 {
    char pad0[0x16];
    u16 unk16;
    u16 unk18;
    char pad1A[6];
} Obj20;

typedef struct BigStruct {
    char pad0[0x8214];
    Entry38 *unk8214;
} BigStruct;

typedef struct Actor {
    char pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    char padA[4];
    s16 unkE;
} Actor;

extern BigStruct D_800EC410;
extern Obj20 *D_800B4E24;
extern s32 D_800EC2CC;

extern void Sound_PlaySEAt_80087AF8(s32, Entry38 *);
extern s32 func_801426D4(Entry38 *, s16 *);

s32 func_801423F8(Actor *arg0) {
    Entry38 *entry;

    entry = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (func_801426D4(entry, &arg0->unkE) != 0) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
    case 5:
        if (arg0->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0xAD, entry);
        }
        arg0->unk6 += 0x40;
        if (entry->unk8 < arg0->unk6) {
            arg0->unk6 = entry->unk8;
            arg0->unk8 = 0x2000;
            if (arg0->unk2 == 5) {
                arg0->unk2 = 6;
            } else {
                arg0->unk2 = 2;
            }
            if (entry->unkE < 0) {
                break;
            }
            D_800B4E24[entry->unkE].unk16 = 0;
        } else {
            entry->unk2 -= 0x40;
            arg0->unk8 += 0x2000 / (entry->unk8 / 64);
            if (arg0->unk8 > 0x2000) {
                arg0->unk8 = 0x2000;
            }
        }
        goto update;
    case 2:
        if (func_801426D4(entry, &arg0->unkE) == 0) {
            if (entry->unkE >= 0) {
                D_800B4E24[entry->unkE].unk16 = 0xFFFF;
            }
            arg0->unk2 = 3;
        }
        break;
    case 3:
        if (arg0->unk6 == entry->unk8) {
            Sound_PlaySEAt_80087AF8(0xAD, entry);
        }
        arg0->unk6 -= 0x40;
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            if (entry->unk4 < D_800EC2CC) {
                arg0->unk2 = 4;
            } else {
                arg0->unk2 = 0;
            }
        } else {
            entry->unk2 += 0x40;
            arg0->unk8 -= 0x2000 / (entry->unk8 / 64);
            if (arg0->unk8 < 0) {
                arg0->unk8 = 0;
            }
        }
    update:
        if (entry->unkE >= 0) {
            D_800B4E24[entry->unkE].unk18 = arg0->unk8;
        }
        break;
    case 4:
    case 6:
        break;
    }
    return 0;
}
