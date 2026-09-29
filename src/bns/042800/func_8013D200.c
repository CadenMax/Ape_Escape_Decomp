#include "ctx.h"

typedef struct Unk8013D200Sub {
    char unk0[4];
    u16 unk4;
} Unk8013D200Sub;

typedef struct Unk8013D200 {
    char unk0[0x5C];
    s16 unk5C;
    char unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char unk81[0x88 - 0x81];
    Unk8013D200Sub *unk88;
    char unk8C[3];
    s8 unk8F;
} Unk8013D200;

extern s32 func_8013D1CC(Unk8013D200 *);
extern void Obj_PlaySE_80055424(Unk8013D200 *, s32);

void func_8013D200(Unk8013D200 *arg0) {
    if (func_8013D1CC(arg0) != 0) {
        arg0->unk80 = 2;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88->unk4;
        Obj_PlaySE_80055424(arg0, 0x62);
        arg0->unk8F = 0;
    }
}
