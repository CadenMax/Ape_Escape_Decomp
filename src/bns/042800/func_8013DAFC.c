#include "ctx.h"

typedef struct Obj {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Obj;

typedef struct Ent38 {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x18 - 0x10];
    u16 unk18;
    u8 pad1A[0x1E - 0x1A];
    s16 unk1E;
    u8 pad20[0x32 - 0x20];
    s16 unk32;
    u8 pad34[0x38 - 0x34];
} Ent38;

typedef struct Ent20 {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0x20 - 0x18];
} Ent20;

typedef struct Glob {
    u8 pad0[0x8214];
    Ent38 *unk8214;
} Glob;

extern Glob D_800EC410;
extern Ent20 *D_800B4E24;

extern void func_8013DC70(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, Ent38 *);

s32 func_8013DAFC(Obj *arg0) {
    Ent38 *ent;
    s32 idx;

    ent = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (arg0->unkA == 1 && ent->unk1E >= 0) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            if (arg0->unk8 == 0) {
                idx = ent->unkE;
                if (idx >= 0) {
                    D_800B4E24[idx].unk16 = 0xFFFF;
                }
            }
            arg0->unk2 = 2;
            if (arg0->unkE >= 0) {
                func_8013DC70(arg0->unkE, 1);
            }
        }
        break;
    case 1:
        if (ent->unk32 >= arg0->unkC * 2) {
            arg0->unk2 = 2;
            if (arg0->unkE >= 0) {
                func_8013DC70(arg0->unkE, 1);
            }
        }
        break;
    case 2:
        if (ent->unk32 >= arg0->unk10 * 2) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            if (arg0->unk12 >= 0) {
                Sound_PlaySEAt_80087AF8(arg0->unk12, ent);
            }
            arg0->unk2 = 3;
        }
        break;
    }
    return 0;
}
