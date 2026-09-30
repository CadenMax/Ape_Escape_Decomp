#include "ctx.h"

typedef struct {
    char pad[0xEC];
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2;
    u16 unkF4;
} StructB;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} StructA;

extern s32 Ground_RampObjHeight_8004F568(StructA *arg0, StructB *arg1);

s32 Ground_RampObjTest_8004F534(StructA *arg0, StructB *arg1, s32 *arg2) {
    s32 temp;

    *arg2 = 0;
    temp = Ground_RampObjHeight_8004F568(arg0, arg1);
    *arg2 = temp;
    return temp != 0;
}
