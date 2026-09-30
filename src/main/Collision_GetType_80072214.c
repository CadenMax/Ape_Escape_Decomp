#include "ctx.h"
typedef struct { char pad[0x4C]; s16 unk4C; } Obj;
typedef struct { s16 unk0; s16 unk2; void *unk4; Obj *unk8; s32 unkC; s32 unk10; } StructC;
extern StructC D_800BBE60_collisionNodes[];
s32 Collision_GetType_80072214(s32 arg0) {
    StructC *base = D_800BBE60_collisionNodes;
    StructC *p = &base[(s16)arg0];
    if (p->unk8 != 0) arg0 = p->unk8->unk4C;
    else arg0 = (s16)arg0;
    if ((u32)arg0 > 0x100) return -2;
    return D_800BBE60_collisionNodes[arg0].unk0;
}
