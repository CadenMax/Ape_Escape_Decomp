#include "ctx.h"

typedef struct Sub8013D6F0 {
    char pad0[4];
    u16 unk4;
} Sub8013D6F0;

typedef struct Obj8013D6F0 {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Sub8013D6F0 *unk88;
    char pad8C[3];
    s8 unk8F;
} Obj8013D6F0;

extern s32 func_8013D6BC(Obj8013D6F0 *);
extern void Obj_PlaySE_80055424(Obj8013D6F0 *, s32);

void func_8013D6F0(Obj8013D6F0 *arg0) {
    if (func_8013D6BC(arg0) != 0) {
        arg0->unk80 = 2;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88->unk4;
        Obj_PlaySE_80055424(arg0, 0x62);
        arg0->unk8F = 0;
    }
}
