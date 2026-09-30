#include "ctx.h"

typedef struct Node800B21B8 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    struct Node800B21B8 *unkC;
} Node800B21B8;

typedef struct Arg788C4 {
    s8 pad[0x4C];
    s16 unk4C;
} Arg788C4;

extern Node800B21B8 *D_800B21B8_collisionHead;

s16 Collision_OwnerType_800788C4(Arg788C4 *arg0) {
    Node800B21B8 *node;
    Node800B21B8 *next;

    if (arg0 == 0) {
        return -1;
    }
    node = D_800B21B8_collisionHead;
    while (node != 0) {
        next = node->unkC;
        if (arg0->unk4C == node->unk2) {
            return node->unk0;
        }
        node = next;
    }
    return -1;
}
