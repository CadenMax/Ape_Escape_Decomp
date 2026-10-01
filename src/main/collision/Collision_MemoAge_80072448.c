#include "ctx.h"

typedef struct Unk800BEF60 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s16 unk8;
    s16 unkA;
} Unk800BEF60;

extern Unk800BEF60 D_800BEF60_collisionMemo[16];

s32 Collision_MemoAge_80072448(void) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        if (D_800BEF60_collisionMemo[i].unk0 >= 0) {
            if (D_800BEF60_collisionMemo[i].unk8 == 0) {
                D_800BEF60_collisionMemo[i].unk0 = -1;
                D_800BEF60_collisionMemo[i].unk2 = 0;
                D_800BEF60_collisionMemo[i].unk8 = 0;
                D_800BEF60_collisionMemo[i].unk4 = 0;
            } else {
                D_800BEF60_collisionMemo[i].unk2++;
            }
        }
    }
    return 0;
}
