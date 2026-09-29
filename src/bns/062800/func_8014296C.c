#include "ctx.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Actor;

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x0E - 0x06];
    s16 unkE;
    u8 pad10[0x28 - 0x10];
    s16 unk28;
    u8 pad2A[0x2E - 0x2A];
    s16 unk2E;
    u8 pad30[0x38 - 0x30];
} Ent;

typedef struct Ent2 {
    u8 pad0[0x14];
    s16 unk14;
    u8 pad16[0x20 - 0x16];
} Ent2;

typedef struct SubB {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18 - 0x04];
} SubB;

typedef struct Globals {
    u8 pad0[0x8214];
    Ent *unk8214;
    u8 pad8218[0x8228 - 0x8218];
    SubB *unk8228;
} Globals;

extern Globals D_800EC410;
extern Ent2 *D_800B4E24;

extern s16 func_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 func_8014296C(Actor *p) {
    Ent *ent;
    SubB *sb;
    s32 state;
    s32 lim;
    s32 idx;
    s32 idx2;
    s16 pos;
    s16 pos2;

    ent = &D_800EC410.unk8214[p->unk4];

    switch (p->unk2) {
    case 0:
        sb = &D_800EC410.unk8228[p->unk8];
        state = sb->unk2;
        if (state == 1) {
            p->unk2 = state;
            p->unk6 = 0;
            p->unk14 = func_800879B8(0, 0x7F);
        }
        break;
    case 1:
        lim = p->unkA;
        p->unk6 = p->unk6 + 1;
        if (lim < p->unk6) {
            p->unk2 = 2;
            p->unk6 = 0;
            Sound_StopSE_80088144(0x7F, p->unk14);
            Sound_PlaySE_800878D0(0x6B);
            ent->unk4 = ent->unk28 + p->unkC;
            ent->unk28 = ent->unk4;
            ent = &D_800EC410.unk8214[p->unk4 + 1];
            pos = ent->unk28 + p->unkC;
            idx = ent->unkE;
            ent->unk4 = pos;
            if (idx >= 0) {
                D_800B4E24[idx].unk14 = pos;
            }
            ent->unk28 = ent->unk4;
        } else {
            ent->unk4 = ent->unk28 + p->unk6 * p->unkC / lim;
            ent = &D_800EC410.unk8214[p->unk4 + 1];
            pos2 = ent->unk28 + p->unk6 * p->unkC / p->unkA;
            idx2 = ent->unkE;
            ent->unk4 = pos2;
            if (idx2 >= 0) {
                D_800B4E24[idx2].unk14 = pos2;
            }
        }
        break;
    case 2:
        p->unk6 = p->unk6 + 1;
        if (p->unk10 < p->unk6) {
            p->unk2 = 3;
            p->unk6 = p->unk10;
        }
        ent->unk2E = 0x168 - p->unk6 * (0x168 - p->unkE) / p->unk10;
        ent = &D_800EC410.unk8214[p->unk4 + 1];
        ent->unk2E = 0x168 - p->unk6 * (0x168 - p->unkE) / p->unk10;
        break;
    }
    return 0;
}
