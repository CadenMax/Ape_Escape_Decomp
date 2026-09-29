#include "ctx.h"

typedef struct StructAEA20 {
    u32 unk0;
    u32 unk4;
} StructAEA20;

typedef struct Struct16C {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} Struct16C;

typedef struct Struct4DC8 {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x78 - 0x5E];
    u8 unk78;
    u8 pad79[0x96 - 0x79];
    s16 unk96;
    u8 pad98[0x128 - 0x98];
    u16 unk128;
    u8 pad12A[0x16C - 0x12A];
    Struct16C *unk16C;
} Struct4DC8;

extern Struct4DC8 *D_800B4DC8_curMonkey;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];
extern int func_80032EA4(void);

s32 func_80033A5C(void) {
    Struct4DC8 *p;

    p = D_800B4DC8_curMonkey;
    if (((D_800AEA20_monkeyActionInfo[p->unk78].unk4 >> 2) & 1) != 0) {
        return D_800B4DC8_curMonkey->unk5C <= D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2;
    }
    return p->unk96 <= (s32)p->unk128;
}
