#include "ctx.h"

typedef struct Struct800BBE60 {
    s16 unk0;
    s16 unk2;
    void *unk4;
    s32 unk8;
    struct Struct800BBE60 *unkC;
    struct Struct800BBE60 *unk10;
} Struct800BBE60;

typedef struct Struct800B21B0 {
    s16 unk0;
    s16 unk2;
} Struct800B21B0;

extern Struct800BBE60 D_800BBE60_collisionNodes[256];
extern Struct800B21B0 D_800B21B0_rcCarEngineSe;
extern Struct800BBE60 *D_800B21B8_collisionHead;
extern Struct800BBE60 *D_800B21BC_collisionTail;
extern s16 D_800F5B38_rcCarFloorObj;

extern void Sound_StopSE_80088144(s32, s16);

s32 Collision_Remove_80072078(void *owner) {
    Struct800BBE60 *found;
    Struct800BBE60 *next;
    s32 i;

    found = 0;
    for (i = 0; i < 0x100; i++) {
        if (D_800BBE60_collisionNodes[i].unk4 == owner) {
            found = &D_800BBE60_collisionNodes[i];
            break;
        }
    }

    if (found == 0) {
        return -1;
    }

    if (found->unk0 == 2) {
        D_800F5B38_rcCarFloorObj = -1;
        if (D_800B21B0_rcCarEngineSe.unk2 != 0) {
            Sound_StopSE_80088144(0x16, D_800B21B0_rcCarEngineSe.unk0);
            D_800B21B0_rcCarEngineSe.unk2 = 0;
        }
    }

    found->unk0 = -1;
    found->unk2 = -1;
    found->unk8 = 0;
    found->unk4 = 0;

    if (D_800B21B8_collisionHead == found) {
        next = found->unkC;
        if (next == 0) {
            D_800B21B8_collisionHead = 0;
            D_800B21BC_collisionTail = 0;
        } else {
            D_800B21B8_collisionHead = next;
            found->unkC->unk10 = 0;
        }
    } else {
        if (D_800B21BC_collisionTail == found) {
            D_800B21BC_collisionTail = found->unk10;
        }
        next = found->unkC;
        if (next == 0) {
            found->unk10->unkC = 0;
        } else {
            found->unk10->unkC = next;
            found->unkC->unk10 = found->unk10;
        }
    }

    found->unkC = 0;
    found->unk10 = 0;
    return 0;
}
