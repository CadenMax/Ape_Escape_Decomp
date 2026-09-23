#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x14 - 0xC];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} CdState;

extern CdState D_80117A2C;
extern void func_8010E41C(s32);
extern void func_8010DFB4(s32);
extern void func_8010DFC8(s32);
extern void func_8010E3F8(s32);
extern s32 func_8010E118(s32, s32);

void func_80110CFC(void) {
    CdState *p;
    if (D_80117A2C.unk30 & 1) {
        func_8010E41C(0);
    }
    p = &D_80117A2C;
    p->unk14 = 0;
    do {
        func_8010DFB4(D_80117A2C.unk24);
        func_8010DFC8(D_80117A2C.unk28);
    } while (0);
    if (D_80117A2C.unk30 & 1) {
        func_8010E3F8(p->unk2C);
    }
    func_8010E118(9, 0);
}
