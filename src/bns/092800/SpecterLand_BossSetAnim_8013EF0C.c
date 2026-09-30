#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor8013EF0C {
    u8 pad[0x5C];
    s16 unk5C;
    u8 pad2[0x74 - 0x5E];
    AnimEntry *unk74;
    u16 unk78;
    u8 unk7A;
    u8 unk7B;
} Actor8013EF0C;

void SpecterLand_BossSetAnim_8013EF0C(Actor8013EF0C *arg0, s32 arg1) {
    if (arg0->unk78 != arg1) {
        u16 temp;

        arg0->unk78 = arg1;
        temp = arg0->unk74[arg1].unk0;
        arg0->unk7A = 1;
        arg0->unk7B = 0;
        arg0->unk5C = temp;
    }
}
