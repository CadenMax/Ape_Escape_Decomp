#include "ctx.h"

typedef struct Obj56 {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[8];
    u16 unk18;
    s8 pad1A[0x38 - 0x1A];
} Obj56;

typedef struct Ent24 {
    s16 unk0;
    s16 unk2;
    s8 pad4[20];
} Ent24;

typedef struct Ent32 {
    s8 pad0[0x16];
    u16 unk16;
    s8 pad18[8];
} Ent32;

typedef struct ArgStruct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} ArgStruct;

typedef struct BigBlock {
    u8 pad0[0x8214];
    Obj56 *unk8214;
    u8 pad8218[0x10];
    Ent24 *unk8228;
} BigBlock;

extern BigBlock D_800EC410;
extern Ent32 *D_800B4E24;

s32 func_8013E120(ArgStruct *arg0) {
    Obj56 *obj;
    Ent24 *ent;
    int i;
    int j;
    int k;

    obj = &D_800EC410.unk8214[arg0->unk4];
    ent = &D_800EC410.unk8228[arg0->unk8];
    if (ent->unk2 != 0) {
        arg0->unk2 = 1;
        if (obj->unk18 & 0x8000) {
            i = obj->unkE;
            if (i >= 0) {
                D_800B4E24[i].unk16 = 0;
            }
        } else {
            obj->unk18 &= 0x7FFF;
            j = obj->unkE;
            if (j >= 0) {
                D_800B4E24[j].unk16 = 0xFFFF;
            }
        }
    } else {
        arg0->unk2 = 0;
        obj->unk18 |= 0x8000;
        k = obj->unkE;
        if (k >= 0) {
            D_800B4E24[k].unk16 = 0;
        }
    }
    arg0->unk6 = 0;
    return 0;
}
