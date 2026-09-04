#include "ctx.h"

typedef struct Sub8013D6F0 Sub8013D6F0;

typedef struct Obj8013D6F0 {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x9A - 0x2C];
    s16 unk9A;
    char pad9C[0x9E - 0x9C];
    s16 unk9E;
    char padA0[0xA4 - 0xA0];
    s16 unkA4;
} Obj8013D6F0;

extern s32 func_8005656C(Obj8013D6F0 *, s32, s32, s32, s32);

s32 func_8013D6BC(Obj8013D6F0 *arg0) {
    return func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) == 0;
}
