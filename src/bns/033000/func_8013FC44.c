#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
} Actor;

extern s32 Player_WithinXZ_80057114(s32 a, s32 b, s32 c);
extern void Obj_PlaySE_80055424(Actor *a, s32 b);

void func_8013FC44(Actor *arg0, s32 arg1) {
    if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0xA00) != 0) {
        Obj_PlaySE_80055424(arg0, arg1);
    }
}
