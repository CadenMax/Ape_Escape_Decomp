#include "ctx.h"

typedef struct Entity {
    char pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x94 - 0x66];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xAA - 0x9A];
    s16 unkAA;
} Entity;

extern s32 func_8002FB70(s32);
extern void func_80055A08(Entity *, s16);

void func_8013E02C(Entity *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 temp_s4;
    s32 temp_v0;

    temp_s4 = (func_8002FB70(arg0->unkAA) * arg2) >> 0xC;
    func_80055A08(arg0, arg1);
    if (arg3 == 0) {
        temp_v0 = ((func_8002FB70(arg0->unkAA) * arg2) >> 0xC) - temp_s4;
        arg0->unk94 = arg0->unk94 + ((arg0->unk64 * temp_v0) >> 0xC);
        arg0->unk98 = arg0->unk98 - ((arg0->unk60 * temp_v0) >> 0xC);
    } else {
        arg0->unk96 = (func_8002FB70(arg0->unkAA) * arg2) >> 0xC;
    }
}
