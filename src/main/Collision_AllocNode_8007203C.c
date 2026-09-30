#include "ctx.h"

typedef struct Unk800BBE60 {
    s16 unk0;
    s16 unk2;
    s8 unk4[0x10];
} Unk800BBE60;

extern Unk800BBE60 D_800BBE60_collisionNodes[256];

Unk800BBE60 *Collision_AllocNode_8007203C(void) {
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (D_800BBE60_collisionNodes[i].unk0 < 0) {
            D_800BBE60_collisionNodes[i].unk2 = i;
            return &D_800BBE60_collisionNodes[i];
        }
    }
    return (Unk800BBE60 *)0;
}
