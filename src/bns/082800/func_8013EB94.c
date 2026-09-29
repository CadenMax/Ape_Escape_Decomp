#include "ctx.h"

typedef struct Obj8013EB94 {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
    s16 unk14;
} Obj8013EB94;

typedef struct Ent38_8013EB94 {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x18 - 0x10];
    u16 unk18;
    u8 pad1A[0x32 - 0x1A];
    s16 unk32;
    u8 pad34[0x38 - 0x34];
} Ent38_8013EB94;

typedef struct Ent18_8013EB94 {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0x18 - 4];
} Ent18_8013EB94;

typedef struct Ent20_8013EB94 {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0x20 - 0x18];
} Ent20_8013EB94;

typedef struct Glob8013EB94 {
    u8 pad0[0x8214];
    Ent38_8013EB94 *unk8214;
    u8 pad8218[0x8228 - 0x8218];
    Ent18_8013EB94 *unk8228;
} Glob8013EB94;

extern Glob8013EB94 D_800EC410;
extern Ent20_8013EB94 *D_800B4E24;

extern s32 func_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 func_8013EB94(Obj8013EB94 *arg0) {
    Ent38_8013EB94 *ent;
    Ent18_8013EB94 *ent2;
    s32 state;
    s32 idx;

    ent = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (arg0->unkA >= 0) {
            ent2 = &D_800EC410.unk8228[arg0->unkA];
            state = ent2->unk2;
            if (state == 1) {
                arg0->unk2 = state;
                arg0->unk6 = 0;
            }
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unk6 >= 0xB) {
            idx = ent->unkE;
            if (idx >= 0) {
                D_800B4E24[idx].unk16 = 0xFFFF;
            }
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            arg0->unk2 = 2;
            if (arg0->unkE > 0) {
                arg0->unk14 = func_800879B8(0, 0xB1);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    case 2:
        if (ent->unk32 >= arg0->unkC) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->unk2 = 3;
            if (arg0->unkE > 0) {
                Sound_StopSE_80088144(0xB1, arg0->unk14);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    }
    return 0;
}
