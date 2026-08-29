#include "ctx.h"

typedef struct Unk8013D208 {
    char unk0[0x78];
    SVECTOR *unk78;
    char unk7C[0x38];
    s32 unkB4;
} Unk8013D208;

extern s32 func_80058344(Unk8013D208 *, SVECTOR *, s16);

void func_8013D208(Unk8013D208 *arg0, s16 arg1) {
    SVECTOR sp10;
    SVECTOR *temp_v1;

    temp_v1 = arg0->unk78;
    sp10.vx = temp_v1->vx;
    sp10.vy = temp_v1->vy + 0x64;
    sp10.vz = temp_v1->vz;
    arg0->unkB4 = func_80058344(arg0, &sp10, arg1);
}
