#include "ctx.h"

typedef struct Unk800BEF60 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s16 unk8;
    s16 unkA;
} Unk800BEF60;

extern Unk800BEF60 D_800BEF60_collisionMemo[];

s32 Collision_MemoIsNew_800723E0(s16 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        if (D_800BEF60_collisionMemo[i].unk0 >= 0) {
            if (arg0 == D_800BEF60_collisionMemo[i].unk0) {
                if (arg1 == D_800BEF60_collisionMemo[i].unk4) {
                    D_800BEF60_collisionMemo[i].unk8++;
                    return 0;
                }
            }
        }
    }
    return 1;
}
