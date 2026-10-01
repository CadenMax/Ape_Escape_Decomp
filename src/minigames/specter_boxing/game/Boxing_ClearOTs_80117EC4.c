#include "ctx.h"

typedef struct {
    u8 pad[0x40];
} Ent;

typedef struct {
    u8 a[0x1000];
    u8 b[0x1000];
} Buf;

extern Ent D_801473D0_hudOts[];
extern Buf D_801477A0_ots[];
extern s16 D_800BCF34_vibSmallTimer[2];
extern s16 D_800BCF38_vibLevel[2];
extern s16 D_800BCF3C_vibLargeTimer[2];
extern void func_80119B08(void *, s32);

void Boxing_ClearOTs_80117EC4(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        func_80119B08(&D_801473D0_hudOts[i], 0x10);
        func_80119B08(D_801477A0_ots[i].a, 0x400);
        func_80119B08(D_801477A0_ots[i].b, 0x400);
    }
}

void func_80117F68(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        D_800BCF34_vibSmallTimer[i] = 0;
        D_800BCF3C_vibLargeTimer[i] = 0;
        D_800BCF38_vibLevel[i] = 0;
    }
}
