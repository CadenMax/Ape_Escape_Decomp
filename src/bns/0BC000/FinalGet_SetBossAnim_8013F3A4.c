#include "ctx.h"

typedef struct AnimEntry {
    u16 unk00;
    u16 unk02;
} AnimEntry;

typedef struct Actor8013F3A4 {
    u8 pad[0x5C];
    s16 unk5C;
    u8 pad2[0x74 - 0x5E];
    AnimEntry *unk74;
    u16 unk78;
    u8 unk7A;
    u8 unk7B;
} Actor8013F3A4;

void FinalGet_SetBossAnim_8013F3A4(Actor8013F3A4 *actor, s32 idx) {
    s16 temp;

    if (actor->unk78 != idx) {
        actor->unk78 = idx;
        temp = actor->unk74[idx].unk00;
        actor->unk7A = 1;
        actor->unk7B = 0;
        actor->unk5C = temp;
    }
}
