#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
} Actor;

extern s32 D_800EC410;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);

void func_8013E358(Actor *arg0) {
    if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x800) != 0) {
        if ((D_800EC410 & 3) == 0) {
            Obj_PlaySE_80055424(arg0, 0x12);
        }
    }
}
