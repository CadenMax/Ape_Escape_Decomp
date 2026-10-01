#include "ctx.h"

typedef struct Unk800E6840 {
    s32 unk0;
    s16 unk4;
    u8 pad6[0x2];
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Unk800E6840;

extern Unk800E6840 D_800E6840_monkeyVoiceQueue[16];

extern void Sound_PlaySEAt_80087AF8(s32, SVECTOR *);

void Monkeys_UpdateVoiceQueue_800337E4(void) {
    SVECTOR pos;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_800E6840_monkeyVoiceQueue[i].unk4 == 0) {
            if (D_800E6840_monkeyVoiceQueue[i].unk0 > 0) {
                pos.vx = D_800E6840_monkeyVoiceQueue[i].unk8;
                pos.vy = D_800E6840_monkeyVoiceQueue[i].unkC;
                pos.vz = D_800E6840_monkeyVoiceQueue[i].unk10;
                Sound_PlaySEAt_80087AF8(D_800E6840_monkeyVoiceQueue[i].unk0, &pos);
            }
        }
        if (D_800E6840_monkeyVoiceQueue[i].unk4 >= 0) {
            D_800E6840_monkeyVoiceQueue[i].unk4--;
        }
    }
}
