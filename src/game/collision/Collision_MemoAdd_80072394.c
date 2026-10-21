#include "ctx.h"

typedef struct Unk800BEF60 {
    s16 kind;                           // 0x00 what was hit: 0 ground, 1 grid node, 2 room object (Collision_QuerySurface); -1 free
    s16 age;                            // 0x02 frames it has survived (0 on add, +1 per frame while still hit)
    s32 key;                            // 0x04 the node / room object pointer (0 for the ground)
    s16 seen;                           // 0x08 hits this frame: 1 on add, +1 per repeat, cleared each frame; 0 at frame end frees it
    s16 unkA;
} Unk800BEF60;

extern Unk800BEF60 D_800BEF60_collisionMemo[];

s32 Collision_MemoAdd_80072394(s16 id, s32 key) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        if (D_800BEF60_collisionMemo[i].kind < 0) {
            D_800BEF60_collisionMemo[i].kind = id;
            D_800BEF60_collisionMemo[i].age = 0;
            D_800BEF60_collisionMemo[i].seen = 1;
            D_800BEF60_collisionMemo[i].key = key;
            return 0;
        }
    }

    return -1;
}
