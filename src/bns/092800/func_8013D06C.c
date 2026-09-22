#include "ctx.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Anim;

typedef struct EntryA {
    s8 pad0[0x18];
    u16 unk18;
    s8 pad1A[0x38 - 0x1A];
} EntryA;

typedef struct Ent20 {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0x20 - 0x18];
} Ent20;

typedef struct Glob {
    s8 pad0[0x8214];
    EntryA *unk8214;
} Glob;

extern Glob D_800EC410;
extern s32 D_800EC2C4;
extern u16 D_800E6A7E;
extern Ent20 *D_800B4E24;

extern void func_80086488(s32, s32);
extern void func_8009B890(s32);
extern s32 func_8009B880(void);
extern void func_8013EEB8(void);
extern void func_800870A8(s32);

s32 func_8013D06C(Anim *arg0) {
    EntryA *ent;

    switch (arg0->unk2) {
    case 0:
        if (D_800EC2C4 >= -0x1BF) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
            ent = &D_800EC410.unk8214[arg0->unk4];
            ent->unk18 &= 0x7FFF;
            if (arg0->unkC >= 0) {
                D_800B4E24[arg0->unkC].unk16 = 0xFFFF;
            }
            func_80086488(2, 0x28);
            func_8009B890(7);
        }
        break;
    case 1:
        if (func_8009B880() == 0) {
            func_80086488(0, 0);
            arg0->unk2 = 3;
            func_8013EEB8();
        }
        break;
    case 2:
        if (D_800EC2C4 >= -0x1BF) {
            arg0->unk2 = 3;
            ent = &D_800EC410.unk8214[arg0->unk4];
            ent->unk18 &= 0x7FFF;
            if (arg0->unkC >= 0) {
                D_800B4E24[arg0->unkC].unk16 = 0xFFFF;
            }
            func_8013EEB8();
        }
        break;
    case 3:
        if (D_800E6A7E == 1) {
            arg0->unk2 = 4;
            ent = &D_800EC410.unk8214[arg0->unk4];
            ent->unk18 |= 0x8000;
            if (arg0->unkC >= 0) {
                D_800B4E24[arg0->unkC].unk16 = 0;
            }
            func_800870A8(2);
            func_8009B890(8);
        }
        break;
    case 4:
        if (func_8009B880() == 0) {
            arg0->unk2 = 5;
        }
        break;
    case 5:
        break;
    }
    return 0;
}
