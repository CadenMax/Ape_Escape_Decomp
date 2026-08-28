#include "ctx.h"

typedef struct SubObj {
    u8 unk0[4];
    u16 unk4;
} SubObj;

typedef struct Obj {
    u8 unk0[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    u8 unk80[8];
    SubObj *unk88;
} Obj;

extern s32 D_80140D50;
extern void func_8013FF58(void);

void func_8014001C(Obj *arg0) {
    if (D_80140D50 != 0) {
        func_8013FF58();
        arg0->unk7F = 1;
        D_80140D50 = 0;
        arg0->unk5C = arg0->unk88->unk4;
    }
}
