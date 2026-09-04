#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg0Struct;

typedef struct {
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
    s16 unk16;
} Struct18;

typedef struct {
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
    s16 unk16;
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Struct38;

typedef struct {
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
    u16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Struct20;

typedef struct {
    u8 pad0[0x8214];
    Struct38 *unk8214;
    u8 pad8218[0x10];
    Struct18 *unk8228;
} BigStruct;

extern BigStruct D_800EC410;
extern Struct20 *D_800B4E24;
extern void func_8004BD2C(void);

s32 func_8013F3F8(Arg0Struct *arg0) {
    s32 sub;
    s32 flag;
    Struct18 *sp;
    s32 idx;
    Struct38 *obj;

    sub = arg0->unk8;
    flag = 0;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (sub >= 0) {
        sp = &D_800EC410.unk8228[sub];
        flag = sp->unk6;
    }
    if (flag != 0) {
        idx = arg0->unkC;
        if (idx >= 0) {
            sp = &D_800EC410.unk8228[idx];
            sp->unk2 = 1;
            obj = &D_800EC410.unk8214[sp->unk4];
            sub = obj->unkE;
            if (sub >= 0) {
                D_800B4E24[sub].unk16 = 0xFFFF;
            }
            obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
        }
        idx = arg0->unkE;
        if (idx >= 0) {
            sp = &D_800EC410.unk8228[idx];
            sp->unk2 = 1;
            obj = &D_800EC410.unk8214[sp->unk4];
            sub = obj->unkE;
            if (sub >= 0) {
                D_800B4E24[sub].unk16 = 0xFFFF;
            }
            obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
        }
        func_8004BD2C();
        arg0->unk2 = 3;
    }
    return 0;
}
