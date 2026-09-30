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

void SpecterLand_BossSetAnim_8013EF0C(Actor8013EF0C *self, s32 anim) {
    if (self->unk78 != anim) {
        u16 frame;

        self->unk78 = anim;
        frame = self->unk74[anim].unk0;
        self->unk7A = 1;
        self->unk7B = 0;
        self->unk5C = frame;
    }
}
