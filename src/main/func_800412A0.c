#include "ctx.h"

typedef struct {
    u8 pad00[0x50];
    s32 unk50;
} StructA;

typedef struct {
    u8 pad00[0x24];
    u16 unk24;
} StructB;

extern StructA *D_800B4DC8_curMonkey;
extern StructB *func_800721D0(s32 arg0);

s32 func_800412A0(void) {
    StructB *v;

    v = func_800721D0(D_800B4DC8_curMonkey->unk50 & 0xFFF);
    return v->unk24 & 0xF0;
}
