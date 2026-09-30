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
    s32 unk0;
    StructB *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} StructC;

extern StructC D_800BBE60_collisionNodes[];

StructB *Collision_GetShape_800721D0(s16 arg0) {
    StructB *ret;

    if ((u16)arg0 <= 0x100) {
        ret = D_800BBE60_collisionNodes[arg0].unk4;
    } else {
        ret = 0;
    }
    return ret;
}
