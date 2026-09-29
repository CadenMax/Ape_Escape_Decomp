#include "ctx.h"

typedef struct Struct800539D4 {
    char unk00[0xA8];
    s16 unkA8;
    s16 unkAA;
} Struct800539D4;

extern void Obj_PlaySE_80055424(Struct800539D4 *, s32);

void func_800539D4(Struct800539D4 *arg0) {
    if (arg0->unkA8 > 0) {
        if (arg0->unkAA == 0) {
            Obj_PlaySE_80055424(arg0, 0xA1);
            arg0->unkAA = 1;
        }
    } else if (arg0->unkAA != 0) {
        arg0->unkAA = 0;
    }
}
