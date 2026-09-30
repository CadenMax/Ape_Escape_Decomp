#include "ctx.h"

typedef struct Unk71EA4A {
    char pad0[0x26];
    u16 unk26;
    char pad28[2];
    s16 unk2A;
} Unk71EA4A;

typedef struct Unk71EA4B {
    char pad0[0x4C];
    s16 unk4C;
} Unk71EA4B;

typedef struct Node71EA4 {
    s16 unk0;
    s16 unk2;
    Unk71EA4A *unk4;
    Unk71EA4B *unk8;
    struct Node71EA4 *unkC;
    struct Node71EA4 *unk10;
} Node71EA4;

typedef struct Unk800B21B0 {
    s16 unk0;
    s16 unk2;
} Unk800B21B0;

extern Node71EA4 *Collision_AllocNode_8007203C(void);
extern s32 func_800A3800(char *, s32);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern char D_800A5E00_strCollisionSetError[];
extern Unk800B21B0 D_800B21B0_rcCarEngineSe;
extern Node71EA4 *D_800B21B8_collisionHead;
extern Node71EA4 *D_800B21BC_collisionTail;

// Registers a collision node {type, shape, owner} in the active list (head
// D_800B21B8_collisionHead, tail D_800B21BC_collisionTail). Out of nodes prints the developers' "Collision_set
// Error %d". 55 callers.
s32 Collision_Set_80071EA4(s32 bodyType, Unk71EA4A *shape, Unk71EA4B *owner) {
    Node71EA4 *node;
    Node71EA4 *last;
    u16 type;

    node = Collision_AllocNode_8007203C();
    if (node == 0) {
        func_800A3800(D_800A5E00_strCollisionSetError, bodyType);
        return -1;
    }

    node->unk0 = bodyType;
    node->unk8 = owner;
    node->unk4 = shape;

    if ((node->unk0 == 1) || (node->unk0 == 3) || (node->unk0 == 4) || (node->unk0 == 5)) {
        if (owner != 0) {
            node->unk8->unk4C = node->unk2;
        }
    }

    if (node->unk0 == 3) {
        node->unk4->unk26 |= 0x8000;
    }

    if (node->unk0 == 2) {
        if (owner != 0) {
            node->unk8->unk4C = node->unk2;
        }
        D_800B21B0_rcCarEngineSe.unk0 = Sound_PlayLooped_800879B8(1, 0x16);
        D_800B21B0_rcCarEngineSe.unk2 = 1;
    }

    node->unk4->unk2A = 0;
    type = node->unk0;
    if (((u32) (type - 6) < 3U) || ((u32) (type - 0xC) < 6U)) {
        node->unk4->unk2A = 1;
    }

    if (D_800B21B8_collisionHead == 0) {
        D_800B21B8_collisionHead = node;
        D_800B21BC_collisionTail = node;
        node->unkC = 0;
        node->unk10 = 0;
    } else {
        last = D_800B21BC_collisionTail;
        D_800B21BC_collisionTail = node;
        last->unkC = node;
        node->unkC = 0;
        node->unk10 = last;
    }
    return 0;
}
