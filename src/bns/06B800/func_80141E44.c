#include "ctx.h"

typedef struct Entry38 {
    char pad0[2];
    s16 unk2;
    char pad4[4];
    s16 unk8;
    char padA[4];
    s16 unkE;
    char pad10[8];
    u16 unk18;
    char pad1A[0x1E];
} Entry38;

typedef struct Obj20 {
    char pad0[0x16];
    s16 unk16;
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
    char pad8[2];
    s16 unkA;
} Actor;

extern BigStruct D_800EC410;
extern Obj20 *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, Entry38 *);

s32 func_80141E44(Actor *arg0) {
    Entry38 *entry;
    s16 val;
    s16 div;
    s16 state;

    entry = &D_800EC410.unk8214[arg0->unk4];
    state = arg0->unk2;
    if (state == 2) goto down;
    if (state < 3) goto end;
    if (state == 4) goto end;
    if (state != 5) goto end;
    if (arg0->unk6 == 0) {
        Sound_PlaySEAt_80087AF8(0xAD, entry);
    }
    val = arg0->unk6 + 0x20;
    arg0->unk6 = val;
    if (entry->unk8 < val) {
        arg0->unk6 = entry->unk8;
        arg0->unk2 = 1;
        arg0->unkA = 0x2000;
        if (entry->unkE >= 0) {
            D_800B4E24[entry->unkE].unk16 = 0;
        } else {
            goto end;
        }

    } else {
        entry->unk2 -= 0x20;
        div = entry->unk8 / 32;
        arg0->unkA += 0x2000 / div;
        if (arg0->unkA > 0x2000) {
            arg0->unkA = 0x2000;
        }
    }
        goto update;
down:
        if (arg0->unk6 == entry->unk8) {
            Sound_PlaySEAt_80087AF8(0xAD, entry);
        }
        arg0->unk6 -= 0x20;
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            arg0->unk2 = 4;
            arg0->unkA = 0;
        } else {
            entry->unk2 += 0x20;
            div = entry->unk8 / 32;
            arg0->unkA -= 0x3000 / div;
            if (arg0->unkA < 0) arg0->unkA = 0;
        }
update:
    if (entry->unkE >= 0) {
        D_800B4E24[entry->unkE].unk18 = arg0->unkA;
    }
end:
    return 0;
}
